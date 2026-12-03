"""Pin square-root and angle primitives separately from compiler instructions."""
import json
from pathlib import Path
import unittest

import code_attribution as a
import link_enginera as e
import verify_control as v

ROOT = Path(__file__).resolve().parents[1]
COUNTS = {'getangle': 20, 'ksqrt': 47, 'initksqrt': 35, 'loadpics': 2}


class EngineMathAttributionTests(unittest.TestCase):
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

    def test_inline_is_assembly_without_guard_overlap(self):
        for name, expected in COUNTS.items():
            self.assertEqual(a.renderer_inline_bytes(name, *self.rows[name]), (expected, 0))

    def test_changed_primitive_or_abi_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            changes = {
                'getangle': [('imul edx', 'imul ecx'),
                             ('parm nomemory [eax]', 'parm nomemory [edx]')],
                'ksqrt': [('shr eax, cl', 'sar eax, cl'),
                          ('parm nomemory [eax]', 'parm nomemory [edx]')],
                'initksqrt': [('shr eax, 1', 'sar eax, 1'),
                             ('parm nomemory [ecx]', 'parm nomemory [edx]')],
                'loadpics': [('rep stosd', 'rep stosb'),
                            ('parm [edi][ecx][eax]', 'parm [eax][ecx][edi]')],
            }
            for old, new in changes[name]:
                self.assertIn(old, text)
                changed = text.replace(old, new, 1)
                self.assertNotEqual(changed, text)
                with self.assertRaises(ValueError):
                    a.renderer_inline_bytes(name, changed, code, patches)
            start = a.RENDER_INLINE_CONTRACTS[name]['inline'][0][0]
            bad = bytearray(code)
            bad[start] ^= 1
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, bytes(bad), patches)

    def test_extra_primitive_call_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            helper = a.RENDER_INLINE_CONTRACTS[name]['helpers'][0]
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text + '\n' + helper + '(0);', code, patches)

    def test_changed_guard_contract_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, code, patches + ((b'12345678', b'12345678', {}, {}, {}),))


if __name__ == '__main__':
    unittest.main()
