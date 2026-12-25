"""A made-up character and animation, stored the way the game stores real ones."""

import struct

ROOT_KIND, MESH_KIND, NODE_KIND, SKIN_KIND, SHAPE_KIND = 0, 1, 9, 64, 65
NO_TURN = (0.0, 0.0, 0.0, 1.0)
IMAGE_IDENT = 2000
SHAPE_IDENT = 7
RED, BLUE = b"\xff\0\0\x80", b"\0\0\xff\x80"


def chunk(name: bytes, body: bytes, last: bool = False) -> bytes:
    body += bytes(-len(body) % 16)
    return struct.pack("<4s3I", name, 0, 0, 0 if last else 16 + len(body)) + body


def upload(address: int, values: int, bits: int, rows: list) -> bytes:
    """One VIF unpack command and its data."""
    code = 0x60 | (values - 1) << 2 | {32: 0, 16: 1, 8: 2}[bits]
    letter = {32: "f", 16: "h", 8: "B"}[bits]
    data = b"".join(struct.pack(f"<{values}{letter}", *row) for row in rows)
    return struct.pack("<I", code << 24 | len(rows) << 16 | address) + data + bytes(-len(data) % 4)


def image() -> bytes:
    """A 2 by 1 texture, red then blue, in 32-bit color."""
    header = struct.pack("<HH5I", 0, 0, 0x31786574, IMAGE_IDENT, 0x20, 0, 0) + bytes(8)
    pixels = struct.pack("<HHIIH", 2, 1, 8, 0x40, 0) + bytes(18)
    packet = bytearray(0x80)
    struct.pack_into("<Q", packet, 0x20, 1 << 48)
    struct.pack_into("<2I", packet, 0x40, 2, 1)
    return header + pixels + bytes(packet) + RED + BLUE


def part(moving_uv: int | None = None) -> bytes:
    """One textured triangle, with a second texture coordinate offset if asked for."""
    material = bytearray(0x100)
    struct.pack_into("<I", material, 0x20, 0x44)
    struct.pack_into("<I", material, 0x64, 0x10 << 15)
    body = bytes(material)
    if moving_uv is not None:
        body += struct.pack("<2I", 0x60 << 24 | 1 << 16 | 0x10, moving_uv)
    body += upload(0x15, 1, 16, [(3,)])
    body += upload(0x20, 3, 16, [(0, 0, 4096)] * 3)
    body += upload(0x21, 2, 16, [(0, 0), (4096, 0), (0, 2048)])
    body += upload(0x22, 4, 8, [(128, 64, 0, 128)] * 3)
    body += upload(0x23, 3, 32, [(0.0, 0.0, 0.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)])
    body += bytes(-len(body) % 16)
    header = bytearray(0x40)
    struct.pack_into("<h", header, 0x04, len(header) + len(body))
    struct.pack_into("<H", header, 0x14, 1)
    if moving_uv is not None:
        struct.pack_into("<4H", header, 0x24, 0x10, 0, 0, 0)
        struct.pack_into("<4H", header, 0x2C, 48, 0, 0, 0)
    return bytes(header) + body


def mesh(moving_uv: int | None = None) -> bytes:
    header, body = bytearray(0x60), part(moving_uv)
    struct.pack_into("<I", header, 0x08, len(header) + len(body))
    struct.pack_into("<I", header, 0x34, 1)
    struct.pack_into("<I", header, 0x40, 1)
    return chunk(b"FPS\0", bytes(header) + body + bytes(0x40) + image())


def skin(bone: int) -> bytes:
    """Fix the whole triangle to one bone, which rests where it's placed."""
    inverse_bind = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -10.0, 0.0)
    record = struct.pack("<3HB9x", 32, 3, 0, 1)
    record = record[:8] + struct.pack("<2I", 16, 16) + bytes([16, 16, 16])
    records = 16 + 4 + len(inverse_bind) * 4
    return chunk(b"FNKS", struct.pack("<4I", 0, 1, records, 0) + struct.pack("<I12f", bone, *inverse_bind)
                 + record.ljust(32, b"\0"))


def shape() -> bytes:
    """Move the last corner by two at the full weight of 100."""
    header = struct.pack("<iIIiIfff", SHAPE_IDENT, 1, 0, 48, 0, 0.0, 0.0, 100.0)
    moved = struct.pack("<3f16xi", 0.0, 0.02, 0.0, 2)
    return chunk(b"FHPM", header + struct.pack("<I12x", 1) + struct.pack("<4I", 1, 0, 48, 0) + moved)


def entry(name: bytes, parent: int, kind: int, position: int, translation: tuple = (0.0, 0.0, 0.0)) -> bytes:
    size = 0x9C
    data = bytearray(size)
    struct.pack_into("<HHiihBB", data, 0, size, 0x8C, parent, position, 0, 0, kind)
    struct.pack_into("<4f3f3f", data, 0x24, *NO_TURN, *translation, 1.0, 1.0, 1.0)
    struct.pack_into("<4f3f3f", data, 0x54, *NO_TURN, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0)
    data[0x8C:0x8C + len(name)] = name
    return bytes(data)


def scene(moving_uv: int | None = None) -> bytes:
    """A root, a bone ten down from it, and a triangle with a skin and a face shape."""
    chunks = (mesh(moving_uv), skin(1), shape())
    entry_count = 5
    scene_size = 16 + (12 + 4 + entry_count * 0x9C + 15) // 16 * 16
    places = [scene_size + sum(map(len, chunks[:index])) for index in range(len(chunks))]
    entries = [
        entry(b"Root", 0, ROOT_KIND, 0),
        entry(b"Bone", 0, NODE_KIND, 0, (0.0, 10.0, 0.0)),
        entry(b"Body", 0, MESH_KIND, places[0]),
        entry(b"Skin", 2, SKIN_KIND, places[1]),
        entry(b"Smile", 2, SHAPE_KIND, places[2]),
    ]
    blocks = struct.pack("<4I", 2, 0, entry_count, 3) + b"".join(entries)
    return chunk(b"FSS\0", blocks) + b"".join(chunks) + chunk(b"DNE\0", b"", last=True)


def track(kind: int, track_type: int, keys: list, layout: str, binding: int | None = None,
          padding: int = 0) -> bytes:
    body = b"" if binding is None else struct.pack("<2i8x", binding, 0)
    body += b"".join(struct.pack(f"<{layout}", *key) for key in keys) + bytes(padding)
    return struct.pack("<4B2hi2B2x", 0, 0, 0, kind, track_type, len(keys), 16 + len(body), 0,
                       0 if binding is None else 2) + body


def animation(nodes: dict, length: float = 60.0) -> bytes:
    """Build an animation from a list of tracks for each node."""
    offset = 16 + 16 + 4 * len(nodes)
    offsets, bodies = [], []
    for name, tracks in nodes.items():
        offsets.append(offset)
        bodies.append(struct.pack("<16sIhhi4x", name.encode(), 0, len(tracks), 0, 0) + b"".join(tracks))
        offset += len(bodies[-1])
    return chunk(b"HFAS", struct.pack("<3if", len(nodes), 0, 8, length)
                 + struct.pack(f"<{len(nodes)}I", *offsets) + b"".join(bodies), last=True)
