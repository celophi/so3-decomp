"""Make sure no function in Splat's assembly gets skipped or misread without an error."""

from pathlib import Path
import unittest

from tools.so3.analysis.splat_functions import functions
from tools.so3.tests.test_sdk import directory

RAW = bytes.fromhex('0800e00300000000')


def function(label, offset=0):
    return (f'nonmatching {label}, 0x8\n\nglabel {label}\n'
            f'    /* {offset:06X} {0x1000 + offset:08X} 0800E003 */  jr $ra\n'
            f'    /* {offset + 4:06X} {0x1004 + offset:08X} 00000000 */   nop\nendlabel {label}\n')


def read(text, count=1):
    path = Path('unit.s')
    path.write_text(text)
    return [details for details, _ in functions(path, RAW * count, 0, len(RAW) * count, 0x1000)]


class SplatFunctionTests(unittest.TestCase):
    def test_quoted_names_are_read_and_jump_tables_are_not(self):
        with directory():
            text = 'nonmatching jtbl_00002000\n\ndlabel jtbl_00002000\n' + function('func_1000')
            found = read(text + function('"@4@__dt__4BaseFv"', 8), count=2)
            self.assertEqual([(details['name'], details['address']) for details in found],
                             [('func_1000', 0x1000), ('@4@__dt__4BaseFv', 0x1008)])

    def test_damaged_functions_are_rejected(self):
        good = function('func_1000')
        damaged = {'no matching endlabel': good.replace('endlabel func_1000\n', '') + function('func_1008', 8),
                   'has no glabel': good.replace('\nglabel func_1000', '\nglabel other'),
                   'not the size': good.replace('0x8', '0xC'),
                   'stale bytes or addresses': good.replace('00001004', '00001008')}
        with directory():
            for message, text in damaged.items():
                with self.subTest(message), self.assertRaisesRegex(ValueError, message):
                    read(text, count=2)


if __name__ == '__main__':
    unittest.main()
