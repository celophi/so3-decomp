"""
This script is used to read the containers I've found on the discs.
It only lists where each member starts and ends.

- PACK is a directory followed by its members.
- ZLS is a chain of wrappers that link to each other.
- A field archive has the characters, animations, maps, and scripts for one area.
- IOPRP is the image with the modules for the PS2's second processor.
"""

import struct

from ..formats import require

PACK_MAGIC = b'PACK'
PACK_HEADER = struct.Struct('<4sHH')
PACK_ENTRY = struct.Struct('<II')

# "ZLS\0", payload size, distance to the previous wrapper, distance to the next one
ZLS_MAGIC = b'ZLS\0'
ZLS_END = b'DNE\0'
ZLS_WRAPPER = struct.Struct('<4sIII')

# Zero, member count, directory size, zero, then a tag, key, size, and offset for each member
# The tags are stored backwards, so CHAR is RAHC.
FIELD_HEADER = struct.Struct('<4I')
FIELD_ENTRY = struct.Struct('<4s3I')

# Name, size of the extra info, member size. The list ends with an all-zero entry.
ROMDIR_ENTRY = struct.Struct('<10sHI')
RESET_NAME = b'RESET\0\0\0\0\0'
ROMDIR_NAME = b'ROMDIR\0\0\0\0'
ROMDIR_ALIGNMENT = 16
# RESET, ROMDIR, and the end marker
ROMDIR_MIN_SIZE = 3 * ROMDIR_ENTRY.size
# This member has the extra info for all the others.
EXTINFO = 'EXTINFO'


def pack_entries(data):
    """List the members of a PACK. This fails if it's really an index into another file."""
    require(len(data) >= PACK_HEADER.size and data[:len(PACK_MAGIC)] == PACK_MAGIC, 'invalid PACK header')
    _, version, count = PACK_HEADER.unpack_from(data)
    require(version == 0, 'unsupported PACK version')
    directory_end = PACK_HEADER.size + count * PACK_ENTRY.size
    require(directory_end <= len(data), 'PACK directory exceeds container')
    entries = [PACK_ENTRY.unpack_from(data, PACK_HEADER.size + index * PACK_ENTRY.size) for index in range(count)]
    starts = [offset for offset, _ in entries] + [len(data)]
    require(all(directory_end <= start <= end <= len(data) for start, end in zip(starts, starts[1:])),
            'PACK offsets are not bounded inline members (possible external index)')
    return [{'index': index, 'offset': start, 'end': end, 'tag': tag}
            for index, ((start, tag), end) in enumerate(zip(entries, starts[1:]))]


def is_field_header(header):
    """Check if these 16 bytes could be the start of a field archive."""
    if len(header) < FIELD_HEADER.size:
        return False
    zero, count, directory_end, reserved = FIELD_HEADER.unpack_from(header)
    return zero == reserved == 0 and count > 0 and directory_end == FIELD_HEADER.size + count * FIELD_ENTRY.size


def field_entries(data, size=None):
    """List the members of a field archive. Pass its size if data is only the directory."""
    size = len(data) if size is None else size
    require(is_field_header(data), 'invalid field archive header')
    _, count, directory_end, _ = FIELD_HEADER.unpack_from(data)
    require(directory_end <= len(data), 'field archive directory exceeds container')
    result = []
    for index in range(count):
        tag, key, length, offset = FIELD_ENTRY.unpack_from(data, FIELD_HEADER.size + index * FIELD_ENTRY.size)
        name = tag[::-1].strip(b'\0')
        require(name.isalnum(), 'invalid field archive tag')
        require(directory_end <= offset and offset + length <= size, 'field archive member exceeds container')
        result.append({'index': index, 'offset': offset, 'end': offset + length, 'tag': name.decode('ascii'), 'key': key})
    return result


def zls_entries(data):
    """Follow a ZLS chain to its end and list each payload."""
    offset = previous_step = 0
    result = []
    while True:
        require(offset + ZLS_WRAPPER.size <= len(data), 'truncated ZLS wrapper')
        magic, size, back, step = ZLS_WRAPPER.unpack_from(data, offset)
        require(back == previous_step, 'incorrect ZLS backward stride')
        if magic == ZLS_END:
            require(size == step == 0, 'invalid ZLS terminator')
            return result
        require(magic == ZLS_MAGIC, 'invalid ZLS signature')
        payload = offset + ZLS_WRAPPER.size
        require(0 < size <= len(data) - payload, 'ZLS payload exceeds container')
        require(step >= ZLS_WRAPPER.size + size and offset + step + ZLS_WRAPPER.size <= len(data),
                'invalid ZLS forward stride')
        result.append({'index': len(result), 'offset': payload, 'end': payload + size, 'wrapper_offset': offset})
        previous_step = step
        offset += step


def align(value, alignment):
    return (value + alignment - 1) & ~(alignment - 1)


def ioprp_entries(data):
    """List the members of an IOPRP image."""
    reset = data[:len(RESET_NAME)]
    romdir = data[ROMDIR_ENTRY.size:ROMDIR_ENTRY.size + len(ROMDIR_NAME)]
    require(len(data) >= ROMDIR_MIN_SIZE and reset == RESET_NAME and romdir == ROMDIR_NAME,
            'unsupported IOPRP ROMDIR placement')
    directory_size = ROMDIR_ENTRY.unpack_from(data, ROMDIR_ENTRY.size)[2]
    require(ROMDIR_MIN_SIZE <= directory_size <= len(data) and directory_size % ROMDIR_ENTRY.size == 0,
            'invalid IOPRP directory size')
    result = []
    offset = extinfo_total = 0
    terminated = False
    for position in range(0, directory_size, ROMDIR_ENTRY.size):
        raw_name, extinfo_size, size = ROMDIR_ENTRY.unpack_from(data, position)
        if raw_name == bytes(len(raw_name)):
            # Everything from the end marker on has to be zero.
            require(extinfo_size == size == 0 and not any(data[position:directory_size]), 'invalid ROMDIR terminator')
            terminated = True
            break
        name = raw_name.split(b'\0', 1)[0].decode('ascii')
        require(name and all(character.isalnum() or character == '_' for character in name), 'invalid IOPRP member name')
        require(offset + size <= len(data), 'IOPRP member exceeds image')
        require(name not in {entry['name'] for entry in result}, 'duplicate IOPRP member')
        result.append({'name': name, 'offset': offset, 'end': offset + size, 'extinfo_size': extinfo_size})
        offset += align(size, ROMDIR_ALIGNMENT)
        extinfo_total += extinfo_size
    require(terminated, 'unterminated IOPRP directory')
    # RESET is empty, and ROMDIR is the directory I just read.
    require(result[0]['end'] == 0 and result[1]['offset'] == 0 and result[1]['end'] == directory_size,
            'incorrect ROMDIR self extent')
    extinfo = next((entry for entry in result if entry['name'] == EXTINFO), None)
    require(extinfo is not None and extinfo['end'] - extinfo['offset'] == extinfo_total,
            'IOPRP extended information size mismatch')
    return result
