"""Verify inline math contracts without crediting their instructions as C."""
import json
from pathlib import Path
import unittest

import code_attribution as a
import link_enginera as e
import verify_control as v

ROOT = Path(__file__).resolve().parents[1]


class RendererViewMathAttributionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        bindings = json.loads((ROOT / 'tools/data/enginera-bindings.json').read_text())['ENGINE']
        module = e.MODULES[1]
        code, fixups, _, _ = e.link(ROOT / 'tools/inputs/rides-again/enginera', module, bindings)
        cls.rows = {}
        for name in ('setview', 'setaspect', 'drawmasks', 'cansee', 'wallfront', 'drawline256', 'fillpolygon', 'draw2dgrid', 'clippoly', 'initengine', 'rotatepoint', 'keepaway', 'lintersect', 'rintersect', 'raytrace', 'preparemirror'):
            _, address, size, _ = next(row for row in v.CODE if row[0] == name)
            cls.rows[name] = ((ROOT / 'src' / (name + '.c')).read_text(),
                              code[address-module.base:address-module.base+size],
                              v.C_CODE_PATCHES[name])
            for start, sequence in a.RENDER_INLINE_CONTRACTS[name]['inline']:
                assert not any(address+start < site+4 and site < address+start+len(sequence)
                               for site in fixups)

    def test_math_bytes_counted_as_assembly(self):
        for name, total, overlap in [('setview', 28, 0), ('setaspect', 16, 0),
                                     ('drawmasks', 58, 18), ('cansee', 28, 28),
                                     ('wallfront', 108, 0), ('drawline256', 80, 80), ('fillpolygon', 34, 26), ('draw2dgrid', 41, 35), ('clippoly', 224, 224), ('initengine', 8, 2), ('rotatepoint', 36, 0), ('keepaway', 28, 4), ('lintersect', 28, 6), ('rintersect', 28, 20), ('raytrace', 32, 14), ('preparemirror', 8, 4)]:
            self.assertEqual(a.renderer_inline_bytes(name, *self.rows[name]), (total, overlap))

    def test_changed_opcode_or_abi_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            changes = [('idiv ebx', 'idiv ecx'),
                       ('parm nomemory [edx] [ebx]', 'parm nomemory [eax] [ebx]')]
            if name == 'drawmasks':
                changes = [('shrd eax, edx, 6', 'shrd eax, edx, 7'),
                           ('parm nomemory [eax][edx][esi][edi]',
                            'parm nomemory [eax][ebx][esi][edi]')]
            if name == 'cansee':
                changes = [('shl eax, 24', 'shl eax, 23'),
                           ('parm nomemory [eax][ebx]', 'parm nomemory [edx][ebx]')]
            if name == 'wallfront':
                changes = [('shrd eax, edx, 2', 'shrd eax, edx, 3'),
                           ('parm nomemory [eax][edx][esi][edi]',
                            'parm nomemory [eax][ebx][esi][edi]')]
            if name == 'drawline256':
                changes = [('sar edx, 20', 'sar edx, 19'),
                           ('parm [edi][eax]', 'parm [eax][edi]')]
            if name == 'fillpolygon':
                changes = [('shrd eax, edx, 16', 'shrd eax, edx, 15'),
                           ('parm nomemory [eax][ebx]', 'parm nomemory [edx][ebx]')]
            if name == 'draw2dgrid':
                changes = [('out dx, ax', 'out dx, al'),
                           ('parm [edx][eax]', 'parm [eax][edx]')]
            if name in ('lintersect', 'rintersect'):
                changes = [('idiv ebx', 'idiv ecx'),
                           ('parm nomemory [eax][ebx]', 'parm nomemory [eax][ecx]')]
            if name == 'keepaway':
                changes = [('adc al,0', 'adc al,1'),
                           ('parm nomemory [ebx]', 'parm nomemory [ecx]')]
            if name == 'rotatepoint':
                changes = [('shrd eax,edx,14', 'shrd eax,edx,15'),
                           ('parm nomemory [eax][edx][esi][edi]', 'parm nomemory [eax][ebx][esi][edi]')]
            if name == 'initengine':
                changes = [('rep stosd', 'rep stosw'),
                           ('parm [edi][ecx][eax]', 'parm [eax][ecx][edi]')]
            if name in ('raytrace', 'preparemirror'):
                changes = [('idiv ecx', 'idiv ebx'),
                           ('parm nomemory [eax][edx][ecx]', 'parm nomemory [eax][edx][ebx]')]
            if name == 'clippoly':
                changes = [('idiv ecx', 'idiv ebx'),
                           ('parm nomemory [eax][edx][ecx]', 'parm nomemory [eax][edx][ebx]')]
            for old, new in changes:
                self.assertIn(old, text)
                with self.assertRaises(ValueError):
                    a.renderer_inline_bytes(name, text.replace(old, new, 1), code, patches)
            start = a.RENDER_INLINE_CONTRACTS[name]['inline'][0][0]
            bad = bytearray(code)
            bad[start] ^= 1
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, bytes(bad), patches)

    def test_extra_math_call_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(
                    name, text + '\n' + a.RENDER_INLINE_CONTRACTS[name]['helpers'][0] + '(1,3);',
                    code, patches)

    def test_changed_guard_contract_rejects(self):
        for name, (text, code, patches) in self.rows.items():
            with self.assertRaises(ValueError):
                a.renderer_inline_bytes(name, text, code, patches + ((b'12345678', b'12345678', {}, {}, {}),))


if __name__ == '__main__':
    unittest.main()
