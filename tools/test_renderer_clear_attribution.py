"""Protect renderer inline accounting and its guarded-byte overlap."""
import copy
import json
from pathlib import Path
import unittest

import code_attribution as a
import link_enginera as e
import verify_control as v

ROOT = Path(__file__).resolve().parents[1]


class RendererClearAttributionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        bindings = json.loads((ROOT / 'tools/data/enginera-bindings.json').read_text())['ENGINE']
        module = e.MODULES[1]
        code, _, _, _ = e.link(ROOT / 'tools/inputs/rides-again/enginera', module, bindings)
        cls.rows = {}
        for name in ('clearview', 'clearallviews'):
            _, address, size, _ = next(row for row in v.CODE if row[0] == name)
            cls.rows[name] = ((ROOT / 'src' / (name + '.c')).read_text(),
                              code[address-module.base:address-module.base+size],
                              v.C_CODE_PATCHES[name])

    def test_inline_is_not_counted_twice(self):
        for name, expected in [('clearview', 183), ('clearallviews', 63)]:
            self.assertEqual(a.renderer_clear_inline_bytes(name, *self.rows[name]),
                             (expected, expected))

    def test_changed_opcode_or_abi_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            for old, new in [('stosb', 'nop'), ('parm [edi][ecx][eax]', 'parm [eax][ecx][edi]')]:
                self.assertIn(old, text)
                with self.assertRaises(ValueError):
                    a.renderer_clear_inline_bytes(name, text.replace(old, new, 1), code, patches)
            start = a.RENDER_CLEAR_INLINE[name]['inline'][0][0]
            bad = bytearray(code)
            bad[start] ^= 1
            with self.assertRaises(ValueError):
                a.renderer_clear_inline_bytes(name, text, bytes(bad), patches)

    def test_extra_primitive_call_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            with self.assertRaises(ValueError):
                a.renderer_clear_inline_bytes(name, text + '\nclearbufbyte(0,0,0);', code, patches)

    def test_changed_guard_mapping_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            bad = list(copy.deepcopy(patches))
            first = list(bad[0])
            first[2] = dict(first[2])
            first[2][10000] = 10000
            bad[0] = tuple(first)
            with self.assertRaises(ValueError):
                a.renderer_clear_inline_bytes(name, text, code, tuple(bad))


if __name__ == '__main__':
    unittest.main()
