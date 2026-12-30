"""Check that analysis downloads are pinned, unpacked, and kept out of Git."""

from contextlib import contextmanager, redirect_stdout
import hashlib
import io
import json
import os
import unittest
from unittest.mock import patch
import zipfile

from tools.so3.analysis import analysis_tools
from tools.so3.tests.test_sdk import directory

ARCHIVE = 'tools/ccc/ccc.zip'


def tool_archive():
    """A zip with one program in it that's marked as executable."""
    contents = io.BytesIO()
    with zipfile.ZipFile(contents, 'w') as archive:
        entry = zipfile.ZipInfo('ccc/stdump')
        entry.external_attr = 0o100755 << 16
        archive.writestr(entry, 'program')
    return contents.getvalue()


@contextmanager
def project(served, expected):
    """A project with one pinned download, where the server answers with `served`."""
    with directory() as root:
        exclude, manifest = root / 'exclude', root / 'manifest.json'
        exclude.write_text('/local/\n/tools/ccc/\n')
        manifest.write_text(json.dumps({'downloads': [
            {'path': ARCHIVE, 'url': 'https://example.invalid/ccc.zip', 'group': 'sdk',
             'sha256': hashlib.sha256(expected).hexdigest()}]}))
        with (patch.multiple(analysis_tools, ROOT=root, MANIFEST=manifest, GIT_EXCLUDE=exclude),
              patch.object(analysis_tools.urllib.request, 'urlopen', side_effect=lambda *_, **__: io.BytesIO(served))
              as urlopen, redirect_stdout(io.StringIO())):
            yield root, urlopen


class AnalysisToolsTests(unittest.TestCase):
    def test_setup_downloads_once_and_repairs_unpacked_files(self):
        data = tool_archive()
        with project(data, data) as (root, urlopen):
            analysis_tools.setup('sdk')
            program = root / 'tools/ccc/ccc/stdump'
            self.assertTrue(os.access(program, os.X_OK))
            self.assertEqual(analysis_tools.checked_file(ARCHIVE), root / ARCHIVE)
            program.write_text('changed')
            analysis_tools.setup('sdk')
            self.assertEqual(program.read_text(), 'program')
            self.assertEqual(urlopen.call_count, 1)
            self.assertEqual((root / 'exclude').read_text(), '/local/\n/tools/ccc/\n/working/\n')

    def test_wrong_download_is_never_saved(self):
        with project(b'something else', tool_archive()) as (root, _):
            with self.assertRaisesRegex(ValueError, 'hash mismatch'):
                analysis_tools.setup('sdk')
            self.assertFalse((root / ARCHIVE).exists())

    def test_changed_download_says_how_to_fix_it(self):
        data = tool_archive()
        with project(data, data) as (root, _):
            analysis_tools.setup('sdk')
            (root / ARCHIVE).write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError, 'run make analysis-tools'):
                analysis_tools.checked_file(ARCHIVE)

    def test_only_the_requested_group_is_downloaded(self):
        data = tool_archive()
        with project(data, data) as (_, urlopen):
            analysis_tools.setup('m2c')
            urlopen.assert_not_called()


if __name__ == '__main__':
    unittest.main()
