#!/usr/bin/env python3
"""
This script is used to pack the game files CI needs into a private image, since they can't go in the repository.
The image itself is built with dockerfiles/ci-inputs.dockerfile.

    make ci-inputs ISO_DISC1=/path/disc1.iso ISO_DISC2=/path/disc2.iso

- `stage` gathers the extracted files the build reads and splits both discs into parts.
- `restore` joins the parts back into the two ISOs and checks them.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile

from tools.so3.build.main import ORIGINAL, ROOT, VERSIONS, original_main
from tools.so3.build.overlays import CONFIGS, load_config
from tools.so3.formats import require

# Small parts keep the uploads to GHCR from timing out. The dockerfile has one COPY for each of the 35.
PART_SIZE = 128 * 1024 * 1024
MAX_PARTS = 35
COPY_CHUNK_SIZE = 8 * 1024 * 1024

DISCS = ('us-disc1', 'us-disc2')
# The build only reads files from disc 1.
EXTRACTED_DISC = Path('disc/us-disc1')
STAGE_OUTPUT = Path('build/ci-inputs')
RESTORE_OUTPUT = Path('build/restored-isos')


def part_count(profile, part_size):
    return (profile['iso_size'] + part_size - 1) // part_size


def part_name(ident, index):
    return f'{ident}.iso.part{index:03}'


def split_iso(source, output, ident, profile, part_size=PART_SIZE):
    """Split a disc image into numbered folders and check its hash."""
    require(source.stat().st_size == profile['iso_size'], f'{source}: ISO size mismatch')
    require(part_count(profile, part_size) <= MAX_PARTS, 'ISO exceeds the part count in dockerfiles/ci-inputs.dockerfile')
    checksum, size, index = hashlib.sha256(), 0, 0
    with source.open('rb') as original:
        while chunk := original.read(part_size):
            require(index < MAX_PARTS, f'{source}: ISO grew while copying')
            # The dockerfile copies from parts/<index>/iso/.
            target = output / f'{index:03}' / 'iso' / part_name(ident, index)
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(chunk)
            checksum.update(chunk)
            size += len(chunk)
            index += 1
    require(size == profile['iso_size'], f'{source}: ISO size changed while copying')
    require(checksum.hexdigest() == profile['iso_sha256'], f'{source}: ISO SHA-256 mismatch')


def join_iso(source, target, ident, profile, part_size=PART_SIZE):
    """Join the parts back into one disc image and check its hash."""
    parts = [source / part_name(ident, index) for index in range(part_count(profile, part_size))]
    require(sorted(source.glob(f'{ident}.iso.part*')) == parts, f'{ident}: missing or unexpected ISO parts')
    checksum = hashlib.sha256()
    remaining = profile['iso_size']
    with target.open('xb') as restored:
        for part in parts:
            size = min(part_size, remaining)
            require(part.stat().st_size == size, f'{part}: incorrect part size')
            with part.open('rb') as stream:
                while chunk := stream.read(COPY_CHUNK_SIZE):
                    restored.write(chunk)
                    checksum.update(chunk)
            remaining -= size
    require(target.stat().st_size == profile['iso_size'], f'{ident}: restored ISO size mismatch')
    require(checksum.hexdigest() == profile['iso_sha256'], f'{ident}: restored ISO SHA-256 mismatch')


def extracted_inputs():
    """Get the extracted files the build reads, as {path: bytes}."""
    inputs = {ORIGINAL: original_main()}
    for path in sorted(CONFIGS.glob('*.yaml')):
        config, data = load_config(path)
        target = Path(config['options']['target_path'])
        require(target.parts[:2] == EXTRACTED_DISC.parts and '..' not in target.parts,
                f'{path}: expected a path under {EXTRACTED_DISC}')
        require(target not in inputs, f'duplicate CI input: {target}')
        inputs[target] = data
    require(len(inputs) > 1, 'no overlay configurations found')
    return inputs


def disc_profiles():
    return json.loads((ROOT / VERSIONS).read_text())['versions']


def stage(output, disc1, disc2):
    """Write everything the dockerfile needs to a new folder."""
    require(not output.exists(), f'{output} already exists; choose a new --output directory')
    inputs = extracted_inputs()
    profiles = disc_profiles()
    output.parent.mkdir(parents=True, exist_ok=True)
    temporary = Path(tempfile.mkdtemp(prefix='.ci-inputs-', dir=output.parent))
    try:
        for path, data in inputs.items():
            target = temporary / path
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        checksums = []
        for ident, source in zip(DISCS, (disc1, disc2)):
            print(f'Splitting and verifying {ident}...', flush=True)
            split_iso(source, temporary / 'parts', ident, profiles[ident])
            checksums.append(f'{profiles[ident]["iso_sha256"]}  {ident}.iso')
        # `sha256sum -c` can read this to check the restored discs.
        (temporary / 'SHA256SUMS').write_text('\n'.join(checksums) + '\n')
        temporary.rename(output)
    finally:
        if temporary.exists():
            shutil.rmtree(temporary)
    print(f'Staged both complete discs and {len(inputs)} extracted files in {output}')


def restore(source, output):
    """Join both discs and write them to a new folder."""
    require(not output.exists(), f'{output} already exists; choose a new --output directory')
    profiles = disc_profiles()
    output.parent.mkdir(parents=True, exist_ok=True)
    temporary = Path(tempfile.mkdtemp(prefix='.restored-isos-', dir=output.parent))
    try:
        for ident in DISCS:
            join_iso(source, temporary / f'{ident}.iso', ident, profiles[ident])
            print(f'Restored and verified {ident}', flush=True)
        temporary.rename(output)
    finally:
        if temporary.exists():
            shutil.rmtree(temporary)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest='command', required=True)
    staging = commands.add_parser('stage', help='prepare a new image build context')
    staging.add_argument('--output', type=Path, default=STAGE_OUTPUT)
    staging.add_argument('--disc1', type=Path, required=True)
    staging.add_argument('--disc2', type=Path, required=True)
    restoring = commands.add_parser('restore', help='restore and hash-check both complete ISOs')
    restoring.add_argument('--input', type=Path, required=True)
    restoring.add_argument('--output', type=Path, default=RESTORE_OUTPUT)
    args = parser.parse_args()
    os.chdir(ROOT)
    try:
        if args.command == 'stage':
            stage(args.output, args.disc1, args.disc2)
        else:
            restore(args.input, args.output)
    except (OSError, ValueError) as error:
        print(f'error: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
