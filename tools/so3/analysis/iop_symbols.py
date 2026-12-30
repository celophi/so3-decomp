"""
This script is used to recover names from the IOP modules on the disc.
The IOP is the PS2's second processor, and some of its modules still have debugging symbols.

- CCC's stdump writes a JSON file and a log for each module.
- summary.json lists how much was found in each one.
- `make sdk-symbols` runs this.
"""

import json
from pathlib import Path
import subprocess
import zipfile

from tools.so3 import ROOT
from tools.so3.analysis.analysis_tools import checked_file
from tools.so3.build.main import sha256
from tools.so3.disc.archives import ioprp_entries

CCC_ARCHIVE = 'tools/ccc/ccc_v2.1_linux-musl.zip'
STDUMP_IN_ARCHIVE = 'ccc_v2.1_linux-musl/stdump'
STDUMP = ROOT / 'tools/ccc' / STDUMP_IN_ARCHIVE

DISC = Path('disc/us-disc1')
DISC_MANIFEST = DISC / 'manifest.json'
# This has the IOP modules the game loads at boot.
IOP_IMAGE = 'iso/IOPRP271.IMG'
ELF_MAGIC = b'\x7fELF'


def check_stdump():
    """Check that stdump is the same as the one in the pinned archive."""
    with zipfile.ZipFile(checked_file(CCC_ARCHIVE)) as archive:
        if not STDUMP.is_file() or STDUMP.read_bytes() != archive.read(STDUMP_IN_ARCHIVE):
            raise ValueError('stdump is missing or changed; run make analysis-tools')


def disc_modules(manifest):
    """List the IOP modules that have their own file on the disc."""
    return [{**module, 'input': str(DISC / module['path'])}
            for module in manifest['modules'] if module['format'] == 'ELF']


def image_modules(manifest, folder):
    """Write out the modules inside the IOP image so stdump can open them."""
    image = next(entry for entry in manifest['files'] if entry['path'] == IOP_IMAGE)
    image_path = DISC / image['path']
    raw_image = image_path.read_bytes()
    if sha256(raw_image) != image['sha256']:
        raise ValueError('IOPRP image hash mismatch')
    folder.mkdir(parents=True, exist_ok=True)
    modules = []
    for entry in ioprp_entries(raw_image):
        raw = raw_image[entry['offset']:entry['end']]
        if not raw.startswith(ELF_MAGIC):
            continue
        path = folder / f"{entry['name']}.elf"
        path.write_bytes(raw)
        modules.append({'input': str(path), 'sha256': sha256(raw),
                        'origin': {'image': str(image_path), 'image_sha256': image['sha256'],
                                   'offset': entry['offset'], 'end': entry['end']}})
    return modules


def dump_symbols(module, output):
    """Run stdump on one module and count what it found."""
    path = Path(module['input'])
    if sha256(path.read_bytes()) != module['sha256']:
        raise ValueError(f'{path}: extraction hash mismatch')
    symbols = output / f'{path.stem}.json'
    log = output / f'{path.stem}.log'
    result = subprocess.run([str(STDUMP), 'json', '--output', str(symbols), str(path)],
                            capture_output=True, text=True)
    log.write_text(result.stdout + result.stderr)
    if result.returncode:
        raise ValueError(f'CCC failed for {path}; see {log}')
    data = json.loads(symbols.read_text())
    summary = {'path': str(path), 'sha256': module['sha256'], 'output': str(symbols),
               'functions': len(data['functions']), 'types': len(data['data_types']),
               'globals': len(data['global_variables']), 'labels': len(data['labels']),
               'source_files': [source.get('name') for source in data['source_files']]}
    if 'origin' in module:
        summary['origin'] = module['origin']
    return summary


def recover_symbols(output):
    """Dump the symbols of every IOP module and write summary.json."""
    check_stdump()
    manifest = json.loads(DISC_MANIFEST.read_text())
    modules = disc_modules(manifest) + image_modules(manifest, output / 'ioprp')
    results = [dump_symbols(module, output) for module in modules]
    (output / 'summary.json').write_text(json.dumps(results, indent=2) + '\n')
    print(f'CCC processed {len(results)} ELF files; '
          f'{sum(result["functions"] for result in results)} function records recovered.')
    return results
