"""
This script is used to read functions out of Splat's assembly and check them against the original game.
The comment on each instruction has its file offset, address, and bytes:

    nonmatching func_00101270, 0x8

    glabel func_00101270
        /* 000670 00101270 0800E003 */  jr         $ra
        /* 000674 00101274 00000000 */   nop
    endlabel func_00101270
"""

import re
from typing import NamedTuple

from tools.so3.build.main import sha256

INSTRUCTION_SIZE = 4

# Splat puts quotes around some C++ names, like templates.
NAME = r'[\w.$]+|"[^"\n]+"'
# Jump tables have a nonmatching line too, but no size.
FUNCTION_HEADER = re.compile(rf'^nonmatching (?:{NAME}), 0x[\da-fA-F]+$', re.M)
FUNCTION = re.compile(rf'^nonmatching (?P<label>{NAME}), (?P<size>0x[\da-fA-F]+)\n.*?'
                      r'^endlabel (?P=label)$', re.M | re.S)
INSTRUCTION = re.compile(r'^[ \t]*/\* ([\da-fA-F]+) ([\da-fA-F]+) ([\da-fA-F]{8}) \*/', re.M)


class FunctionText(NamedTuple):
    """One function's assembly, from nonmatching to endlabel."""
    name: str
    size: int
    text: str


def function_texts(path):
    """Split an assembly file into its functions."""
    assembly = path.read_text()
    found = list(FUNCTION.finditer(assembly))
    # A function without an endlabel would run into the next one.
    if len(found) != len(FUNCTION_HEADER.findall(assembly)):
        raise ValueError(f'{path}: a function has no matching endlabel')
    for match in found:
        if f'\nglabel {match["label"]}\n' not in match[0]:
            raise ValueError(f'{path}: {match["label"]} has no glabel')
        yield FunctionText(match['label'].strip('"'), int(match['size'], 16), match[0])


def check_function(path, function, original, start, end, base):
    """Check a function against the original binary, and return its details and bytes."""
    instructions = [(int(offset, 16), int(address, 16), bytes.fromhex(word))
                    for offset, address, word in INSTRUCTION.findall(function.text)]
    raw = b''.join(word for _, _, word in instructions)
    if not raw or len(raw) != function.size:
        raise ValueError(f'{path}: {function.name} is not the size its header says')
    first = instructions[0][0]
    in_order = all(offset == first + index * INSTRUCTION_SIZE and address == base + offset
                   for index, (offset, address, _) in enumerate(instructions))
    in_unit = start <= first and first + len(raw) <= end
    if not in_order or not in_unit or original[first:first + len(raw)] != raw:
        raise ValueError(f'{path}: stale bytes or addresses in {function.name}; run make split')
    return {'name': function.name, 'offset': first, 'address': base + first,
            'size': len(raw), 'sha256': sha256(raw)}, raw


def functions(path, original, start, end, base):
    """Read every function in an assembly file, as (details, bytes)."""
    for function in function_texts(path):
        yield check_function(path, function, original, start, end, base)
