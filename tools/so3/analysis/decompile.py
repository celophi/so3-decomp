#!/usr/bin/env python3
"""
This script is used to make a first draft of a function with m2c.
The draft almost never matches straight away, but it's a better start than a blank file.

    make decompile MODULE=1070-00 FUNCTION=func_00288650 [CONTEXT=working/context.h] [LANGUAGE=c++]

- Each run gets a new folder in working/matching/<function>/<module>/m2c/.
- `target.s` is the assembly m2c read, and `draft.c` or `draft.cpp` is what it wrote.
- `run.json` lists everything that went in, and `stderr.txt` has any errors.
- `make m2c` downloads m2c first.
"""

import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tarfile

from tools.so3 import ROOT
from tools.so3.analysis.analysis_tools import checked_file, manifest
from tools.so3.analysis.splat_functions import check_function, function_texts
from tools.so3.build.driver import full_asm_path
from tools.so3.build.main import MAIN_CONFIG, sha256
from tools.so3.build.overlays import CONFIGS, OVERLAY_NAME, load_module
from tools.so3.build.sdk import code_units

MATCHING = Path('working/matching')
MAX_RUNS = 9999

M2C_TARGET = 'mipsee-mwcc-{language}'
SOURCE_SUFFIXES = {'c': 'c', 'c++': 'cpp'}

# Splat sets these at the top of each file, so a single function needs them too.
ASSEMBLY_PRELUDE = '.set noat\n.set noreorder\n'

FUNCTION_NAME = re.compile(r'[A-Za-z_][\w.$]*')


def m2c_entry():
    """Find m2c and check that none of its files have changed."""
    revision = manifest()['m2c_revision']
    archive = checked_file(f'tools/m2c/{revision}.tar.gz')
    with tarfile.open(archive) as source:
        for member in source.getmembers():
            if member.isfile():
                path = archive.parent / member.name
                if not path.is_file() or path.read_bytes() != source.extractfile(member).read():
                    raise ValueError(f'{path}: changed; run make m2c')
    return archive.parent / f'm2c-{revision}/m2c.py', revision


def function_input(config, original, name):
    """Find a function in the module, and return its details and assembly."""
    found = []
    for unit in code_units(config):
        assembly = full_asm_path(config['options'], Path(unit['source']))
        if not assembly.is_file():
            raise ValueError(f'{assembly}: missing; run make split')
        for function in function_texts(assembly):
            if function.name != name:
                continue
            details, _ = check_function(assembly, function, original, unit['start'], unit['end'], unit['base'])
            found.append(({**details, 'source': unit['source'], 'assembly': str(assembly)},
                          ASSEMBLY_PRELUDE + function.text + '\n'))
    if len(found) != 1:
        raise ValueError(f'expected one configured function named {name}; found {len(found)}')
    return found[0]


def reserve_run(function, module):
    """Create the next free run folder, like run-001."""
    parent = ROOT / MATCHING / function / module / 'm2c'
    parent.mkdir(parents=True, exist_ok=True)
    for number in range(1, MAX_RUNS + 1):
        folder = parent / f'run-{number:03d}'
        try:
            # This fails if the folder exists, so two runs can't share one.
            folder.mkdir()
            return folder
        except FileExistsError:
            continue
    raise ValueError(f'{parent}: too many runs')


def module_config_path(module):
    path = MAIN_CONFIG if module == 'main' else CONFIGS / f'{module}.yaml'
    if not (ROOT / path).is_file():
        raise ValueError(f'there is no module called {module}; the names are in {CONFIGS}/')
    return path


def check_names(module, function):
    if not OVERLAY_NAME.fullmatch(module):
        raise ValueError('module must be main or an overlay name such as lib or 1070-00')
    if not FUNCTION_NAME.fullmatch(function):
        raise ValueError('invalid function name')


def source_language(source):
    return 'c++' if source.endswith('.cpp') else 'c'


def m2c_command(entry, target, folder, has_context):
    command = [sys.executable, str(entry), '--target', target, '--no-cache']
    if has_context:
        command += ['--context', str(folder / 'context.h')]
    return [*command, str(folder / 'target.s')]


def decompile(module, function, context=None, language=None):
    """Write a draft of one function into a new run folder."""
    check_names(module, function)
    config, original = load_module(ROOT / module_config_path(module))
    identity, assembly = function_input(config, original, function)
    entry, revision = m2c_entry()
    context_bytes = context.read_bytes() if context else None
    # Use the same language as the source file by default.
    language = language or source_language(identity['source'])
    if language not in SOURCE_SUFFIXES:
        raise ValueError('language must be c or c++')
    target = M2C_TARGET.format(language=language)

    folder = reserve_run(function, module)
    (folder / 'target.s').write_text(assembly)
    if context_bytes is not None:
        (folder / 'context.h').write_bytes(context_bytes)
    command = m2c_command(entry, target, folder, context_bytes is not None)
    result = subprocess.run(command, capture_output=True, text=True)
    (folder / f'draft.{SOURCE_SUFFIXES[language]}').write_text(result.stdout)
    (folder / 'stderr.txt').write_text(result.stderr)
    metadata = {**identity, 'module': module, 'binary': config['options']['target_path'],
                'binary_sha256': sha256(original), 'm2c_revision': revision, 'target': target,
                'assembly_sha256': sha256(assembly.encode()),
                'context_sha256': sha256(context_bytes) if context_bytes is not None else None,
                'command': command, 'exit_code': result.returncode,
                'status': 'draft' if result.returncode == 0 else 'failed'}
    (folder / 'run.json').write_text(json.dumps(metadata, indent=2) + '\n')
    print(folder.relative_to(ROOT))
    if result.returncode:
        raise ValueError(f'm2c failed; see {folder.relative_to(ROOT)} for output and stderr')
    return folder


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('module', help='main or an overlay name, e.g. lib or 1070-00')
    parser.add_argument('function', help='exact Splat symbol name')
    parser.add_argument('--context', type=Path, help='preprocessed C declarations and types')
    parser.add_argument('--language', choices=('c', 'c++'), help='override the configured source language')
    args = parser.parse_args()
    os.chdir(ROOT)
    try:
        decompile(args.module, args.function, args.context, args.language)
        return 0
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f'error: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    raise SystemExit(main())
