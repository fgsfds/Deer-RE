"""Keep slope primitive instructions and guard overlap out of compiler credit."""
import json
from pathlib import Path
import unittest

import code_attribution as a
import link_enginera as e
import verify_control as v

ROOT = Path(__file__).resolve().parents[1]
COUNTS = {'getceilzofslope': (69, 11), 'getflorzofslope': (69, 11),
          'getzsofslope': (73, 10), 'alignceilslope': (51, 4),
          'alignflorslope': (51, 4)}


class SlopeMathAttributionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        bindings = json.loads((ROOT / 'tools/data/enginera-bindings.json').read_text())['ENGINE']
        module = e.MODULES[1]
        code, _, _, _ = e.link(ROOT / 'tools/inputs/rides-again/enginera', module, bindings)
        cls.rows = {}
        for name in COUNTS:
            _, address, size, _ = next(row for row in v.CODE if row[0] == name)
            cls.rows[name] = ((ROOT / 'src' / (name + '.c')).read_text(),
                              code[address-module.base:address-module.base+size],
                              v.C_CODE_PATCHES[name])

    def test_inline_and_guard_overlap_counted_once(self):
        for name, expected in COUNTS.items():
            with self.subTest(name=name):
                self.assertEqual(a.renderer_inline_bytes(name, *self.rows[name]), expected)

    def test_changed_opcode_abi_or_table_operand_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            for old, new in [('test eax, 0xff000000', 'test eax, 0xffff0000'),
                             ('parm nomemory [eax]', 'parm nomemory [edx]'),
                             ('shlookup[ebx*2+8192]', 'shlookup[ebx*2+8194]')]:
                self.assertIn(old, text)
                with self.assertRaises(ValueError):
                    a.renderer_inline_bytes(name, text.replace(old, new, 1), code, patches)
            start = a.RENDER_INLINE_CONTRACTS[name]['inline'][0][0]
            bad = bytearray(code)
            bad[start] ^= 1
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, bytes(bad), patches)

    def test_extra_primitive_call_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text + '\nnsqrtasm(0);', code, patches)

    def test_changed_guard_mapping_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            bad = list(patches)
            first = list(bad[0])
            first[2] = dict(first[2])
            first[2][10000] = 10000
            bad[0] = tuple(first)
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, code, tuple(bad))


if __name__ == '__main__':
    unittest.main()
