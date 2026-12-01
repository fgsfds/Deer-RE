from dataclasses import replace
import struct
import unittest

from omf_fixups import Fixup
from verify_control import split_script_interpreter_context


PREFIX = bytes.fromhex(
    '5589e55285c0740983050000000008eb1ca1000000008b40048b10a300000000'
    '83fa0a750d83c008a300000000e8000000008d65fc5a5dc3')


class ScriptInterpreterContextTests(unittest.TestCase):
    def fixture(self):
        code = bytearray(PREFIX + bytes(23114 - len(PREFIX)))
        def fix(site, target=(0, 1), relative=False):
            return Fixup(segment=1, offset=site, width=4, location=9,
                         relative=relative, frame=(1, 2), target=target, displacement=0)
        fixes = [fix(site, (2, 1)) for site in (10, 18, 28, 41)]
        fixes.append(fix(46, (2, 2), True))
        for site in range(56, 772, 4):
            struct.pack_into('<I', code, site, 772)
            fixes.append(fix(site))
        for site, target in zip(range(800, 848, 8), (0, 580, 596, 640, 656, 700)):
            struct.pack_into('<I', code, site, target + 56)
            fixes.append(fix(site))
        fixes.append(fix(900, (2, 3)))
        return (code, fixes, [None, '_insptr', 'parse_', '_killit_flag'],
                [None, {'cls': 'CODE'}], [(1, 0, 'parseifelse_'), (1, 772, 'parse_')])

    def test_rebases_every_internal_target_once_and_preserves_external_identity(self):
        args = self.fixture()
        code, fixes = split_script_interpreter_context(*args)
        self.assertEqual(len(code), 23058)
        self.assertEqual(len(fixes), 186)
        self.assertEqual([struct.unpack_from('<I', code, site)[0]
                          for site in range(0, 716, 4)], [716] * 179)
        self.assertEqual([struct.unpack_from('<I', code, site - 56)[0]
                          for site in range(800, 848, 8)], [0, 580, 596, 640, 656, 700])
        self.assertEqual(fixes, [replace(fix, offset=fix.offset - 56) for fix in args[1][5:]])

    def test_rejects_changed_prefix_publics_and_size(self):
        for kind in ('bytes', 'public', 'size'):
            args = self.fixture()
            if kind == 'bytes': args[0][5] ^= 1
            elif kind == 'public': args[4][-1] = (1, 773, 'parse_')
            else: args[0].append(0)
            with self.subTest(kind=kind), self.assertRaises(ValueError):
                split_script_interpreter_context(*args)

    def test_rejects_missing_or_changed_helper_relocation(self):
        for kind in ('missing', 'symbol', 'relative', 'frame', 'displacement'):
            args = self.fixture()
            if kind == 'missing': args[1].pop(0)
            elif kind == 'symbol': args[1][0] = replace(args[1][0], target=(2, 3))
            elif kind == 'relative': args[1][0] = replace(args[1][0], relative=True)
            elif kind == 'frame': args[1][0] = replace(args[1][0], frame=(1, 1))
            else: args[1][0] = replace(args[1][0], displacement=4)
            with self.subTest(kind=kind), self.assertRaises(ValueError):
                split_script_interpreter_context(*args)

    def test_rejects_missing_table_operand_and_invalid_internal_target(self):
        for kind in ('missing', 'relative', 'segment', 'before', 'beyond', 'table_base'):
            args = self.fixture()
            if kind == 'missing': args[1].pop(5)
            elif kind == 'relative': args[1][5] = replace(args[1][5], relative=True)
            elif kind == 'segment': args[1][5] = replace(args[1][5], target=(0, 2))
            elif kind == 'before': struct.pack_into('<I', args[0], 56, 771)
            elif kind == 'beyond': struct.pack_into('<I', args[0], 56, len(args[0]))
            else: struct.pack_into('<I', args[0], 800, 57)
            with self.subTest(kind=kind), self.assertRaises(ValueError):
                split_script_interpreter_context(*args)

    def test_rejects_malformed_body_operand(self):
        for change in ({'offset': -1}, {'offset': 23113}, {'frame': (1, 1)},
                       {'width': 2}, {'location': 13}, {'target': (1, 1)}):
            args = self.fixture()
            args[1][-1] = replace(args[1][-1], **change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                split_script_interpreter_context(*args)


if __name__ == '__main__':
    unittest.main()
