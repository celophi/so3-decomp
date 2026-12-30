#!/usr/bin/env python3
"""
This script is used to download the extra tools I use to analyse the game.
You don't need any of these to build it.

- `make analysis-tools` downloads the SDK byte patterns and CCC for identify_sdk.py.
- `make m2c` downloads the decompiler for `make decompile`.
"""

import argparse
import json
from pathlib import Path
import sys
import tarfile
import urllib.request
import zipfile

from tools.so3 import ROOT
from tools.so3.build.main import sha256

MANIFEST = ROOT / 'config/manifests/analysis-tools.json'
GIT_EXCLUDE = ROOT / '.git/info/exclude'
DOWNLOAD_TIMEOUT_SECONDS = 60
MAKE_COMMANDS = {'sdk': 'make analysis-tools', 'm2c': 'make m2c'}


def manifest():
    return json.loads(MANIFEST.read_text())


def is_intact(record):
    """Check that a file is downloaded and its hash is right."""
    path = ROOT / record['path']
    return path.is_file() and sha256(path.read_bytes()) == record['sha256']


def checked_file(path):
    """Get the path to a downloaded file, after checking its hash."""
    record = next(record for record in manifest()['downloads'] if record['path'] == path)
    if not is_intact(record):
        raise ValueError(f'{path}: missing or changed; run {MAKE_COMMANDS[record["group"]]}')
    return ROOT / path


def exclude_from_git(records):
    """Hide the download folders and working/ from Git, only in this checkout."""
    folders = sorted({'/'.join(Path(record['path']).parts[:2]) for record in records})
    text = GIT_EXCLUDE.read_text()
    missing = [rule for folder in [*folders, 'working'] if (rule := f'/{folder}/') not in text.splitlines()]
    if missing:
        GIT_EXCLUDE.write_text('\n'.join([text.rstrip('\n'), *missing]) + '\n')


def download(record):
    """Download one file and check its hash before saving it."""
    with urllib.request.urlopen(record['url'], timeout=DOWNLOAD_TIMEOUT_SECONDS) as response:
        data = response.read()
    if sha256(data) != record['sha256']:
        raise ValueError(f'{record["path"]}: download hash mismatch')
    path = ROOT / record['path']
    path.parent.mkdir(parents=True, exist_ok=True)
    # Rename at the end so a stopped download can't leave a broken file.
    temporary = path.with_name(path.name + '.tmp')
    temporary.write_bytes(data)
    temporary.replace(path)


def unpack_zip(path):
    with zipfile.ZipFile(path) as archive:
        for entry in archive.infolist():
            unpacked = Path(archive.extract(entry, path.parent))
            # zipfile drops permissions, and the tools need them to run.
            permissions = (entry.external_attr >> 16) & 0o777
            if permissions and not entry.is_dir():
                unpacked.chmod(permissions)


def unpack(path):
    """Unpack a zip or tar.gz next to itself. Other files are left alone."""
    if path.name.endswith('.zip'):
        unpack_zip(path)
    elif path.name.endswith('.tar.gz'):
        with tarfile.open(path) as archive:
            archive.extractall(path.parent, filter='data')


def setup(group='sdk'):
    """Download whatever is missing from one group of tools, then unpack it."""
    records = manifest()['downloads']
    exclude_from_git(records)
    for record in records:
        if record['group'] != group:
            continue
        if not is_intact(record):
            download(record)
        # Unpacking every time also repairs any changed files.
        unpack(ROOT / record['path'])
        print(f'Checked {record["path"]}')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--tool', choices=tuple(MAKE_COMMANDS), default='sdk', help='which group to download')
    args = parser.parse_args()
    try:
        setup(args.tool)
        return 0
    except (OSError, ValueError) as error:
        print(f'error: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    raise SystemExit(main())
