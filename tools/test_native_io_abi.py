"""Keep foreign I/O declarations consistent with the pinned native code.

read_ (0x615b2), lseek_ (0x616b2) and write_ (0x61c43) preserve
ECX/ESI/EDI/EBP and may change EAX/EBX/EDX. A narrower declaration lets
Watcom reuse outgoing argument registers across calls, which is unsafe.
"""
import json
from pathlib import Path
import re
import unittest

from verify_control import C_SYMBOL_BINDINGS

ROOT = Path(__file__).resolve().parents[1]


def clobbers(text, alias):
    pattern = (r'^\s*#pragma\s+aux\s+(?:\([^)]*\)\s+)?' + re.escape(alias)
               + r'\s+[^;\n]*?\bmodify\s+exact\s+\[([^]]*)\]')
    matches = re.findall(pattern, text, re.M)
    return set(matches[0].lower().split()) if len(matches) == 1 else None


class NativeIoAbiTests(unittest.TestCase):
    def setUp(self):
        bindings = json.loads((ROOT / 'tools/data/enginera-bindings.json').read_text())
        self.targets = {tuple(bindings[module][symbol]): symbol for module, symbol in
                        [('CACHE1D', 'read_'), ('CACHE1D', 'lseek_'), ('ENGINE', 'write_')]}
        self.callers = []
        for name, entries in C_SYMBOL_BINDINGS.items():
            source = ROOT / 'src' / (name + '.c')
            if not source.exists():
                continue
            for symbol, target in entries.items():
                if tuple(target) in self.targets:
                    alias = symbol[:-1] if symbol.endswith('_') else symbol.lstrip('_')
                    self.callers.append((name, alias, self.targets[tuple(target)]))

    def test_bound_native_io_callers_declare_observed_register_changes(self):
        self.assertEqual({native for _, _, native in self.callers},
                         {'read_', 'lseek_', 'write_'})
        for name, alias, native in self.callers:
            with self.subTest(source=name, helper=alias, native=native):
                text = (ROOT / 'src' / (name + '.c')).read_text()
                self.assertEqual(clobbers(text, alias), {'eax', 'ebx', 'edx'})

    def test_copied_foreign_declarations_keep_the_same_contract(self):
        # Several score sources copy the shared declarations without calling
        # every helper; keep those declarations accurate for later changes too.
        aliases = {alias for _, alias, _ in self.callers}
        for source in (ROOT / 'src').glob('*.c'):
            text = source.read_text()
            for alias in aliases:
                if re.search(r'^\s*#pragma\s+aux\s+' + re.escape(alias) + r'\b', text, re.M):
                    with self.subTest(source=source.name, helper=alias):
                        self.assertEqual(clobbers(text, alias), {'eax', 'ebx', 'edx'})

    def test_strcpy_callers_declare_source_pointer_change(self):
        bindings = json.loads((ROOT / 'tools/data/enginera-bindings.json').read_text())
        target = tuple(bindings['ENGINE']['strcpy_'])
        callers = [(name, symbol[:-1]) for name, entries in C_SYMBOL_BINDINGS.items()
                   for symbol, address in entries.items() if tuple(address) == target]
        self.assertTrue(callers)
        for name, alias in callers:
            with self.subTest(source=name, helper=alias):
                text = (ROOT / 'src' / (name + '.c')).read_text()
                # Native 0x61e18 saves ECX and destination EAX, but advances EDX.
                self.assertEqual(clobbers(text, alias), {'eax', 'edx'})


if __name__ == '__main__':
    unittest.main()
