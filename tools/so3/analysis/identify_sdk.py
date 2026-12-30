#!/usr/bin/env python3
"""
This script is used to help find Sony SDK code in the game and recover some names from IOP.
We can usually ignore SDK code so long as we can identify it from part of the matching decompilation.

- `scan` compares every function with named byte patterns from ghidra.
- `symbols` looks at the modules for the PS2's second processor instead.
- `make sdk-scan` and `make sdk-symbols` run both of these.
"""

import argparse
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import xml.etree.ElementTree as ET

from tools.so3 import ROOT
from tools.so3.analysis.analysis_tools import checked_file
from tools.so3.analysis.iop_symbols import recover_symbols
from tools.so3.analysis.splat_functions import functions
from tools.so3.build.driver import full_asm_path
from tools.so3.build.main import module_name, sha256
from tools.so3.build.overlays import load_module, module_configs
from tools.so3.build.sdk import code_units

PATTERNS = 'tools/ghidra-emotionengine-reloaded/r5900_LE_patterns.xml'
OUTPUT = Path('working/sdk-identification')
SCAN_SCHEMA_VERSION = 1

# Current file list for SDK possible code
SCANNED_KINDS = ('asm', 'c', 'cpp')

# This only accepts bytes without dots, like 0x27bdfff0, since I look for exact matches.
EXACT_BYTES = re.compile(r'0x(?:[\da-fA-F]{2})+')


def named_patterns(path):
    """Read the patterns that name a function and write out every byte, as {bytes: [names]}."""
    names = defaultdict(set)
    for pattern in ET.parse(path).getroot().findall('pattern'):
        function = pattern.find('funcstart')
        if function is None or 'label' not in function.attrib:
            continue
        name = function.attrib['label']
        data = pattern.findall('data')
        if len(data) != 1 or not data[0].text:
            raise ValueError(f'unsupported named pattern structure: {name}')
        tokens = data[0].text.split()
        if not all(EXACT_BYTES.fullmatch(token) for token in tokens):
            raise ValueError(f'non-exact named pattern: {name}')
        raw = bytes.fromhex(''.join(token.removeprefix('0x') for token in tokens))
        names[raw].add(name)
    return {raw: sorted(aliases) for raw, aliases in names.items()}


def module_functions(config, original):
    """Iterate through every function in a module"""
    for unit in code_units(config, SCANNED_KINDS):
        assembly = full_asm_path(config['options'], Path(unit['source']))
        for details, raw in functions(assembly, original, unit['start'], unit['end'], unit['base']):
            yield details, raw, {'source': unit['source'], 'asm': str(assembly)}


def scan(output):
    """Match every function against the named patterns and then write scan.json."""
    pattern_file = checked_file(PATTERNS)
    patterns = named_patterns(pattern_file)
    matches, scanned = [], Counter()
    for path in module_configs():
        config, original = load_module(path)
        module = module_name(path)
        binary = {'binary': config['options']['target_path'], 'binary_sha256': sha256(original)}
        for details, raw, unit in module_functions(config, original):
            scanned[module] += 1
            if raw in patterns:
                matches.append({**details, 'module': module, 'aliases': patterns[raw], **binary, **unit})
    matches.sort(key=lambda match: (match['module'], match['offset']))
    report = {'schema_version': SCAN_SCHEMA_VERSION, 'patterns': PATTERNS,
              'patterns_sha256': sha256(pattern_file.read_bytes()),
              'named_patterns': sum(map(len, patterns.values())), 'unique_patterns': len(patterns),
              'scanned_functions': scanned, 'matches': matches}
    output.mkdir(parents=True, exist_ok=True)
    (output / 'scan.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f'Scanned {scanned.total():,} functions; {len(matches)} exact full-function matches.')
    print(dict(Counter(match['module'] for match in matches)))
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=('scan', 'symbols'))
    parser.add_argument('--output', type=Path, default=OUTPUT)
    args = parser.parse_args()
    os.chdir(ROOT)
    try:
        if args.command == 'scan':
            scan(args.output)
        else:
            recover_symbols(args.output / 'symbols')
        return 0
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f'error: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    raise SystemExit(main())
