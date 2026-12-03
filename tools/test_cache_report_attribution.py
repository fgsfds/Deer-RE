"""Fail-closed coverage for the cache diagnostic BIOS call."""
from pathlib import Path
import unittest
from code_attribution import CACHE_REPORT_GUARD_RANGES, cache_report_inline_bytes
from verify_control import C_CODE_PATCHES


class CacheReportAttributionTests(unittest.TestCase):
    def setUp(self):
        self.text = (Path(__file__).resolve().parents[1] / 'src/reportandexit.c').read_text()
        self.patches = list(C_CODE_PATCHES['reportandexit'])
        self.payload = bytearray(215)
        for (start, end), patch in zip(CACHE_REPORT_GUARD_RANGES, self.patches):
            self.payload[start:end] = patch[1]
        self.payload[13:15] = b'\xcd\x10'

    def verify(self):
        return cache_report_inline_bytes(self.text, self.payload, self.patches)

    def test_counts_only_the_bios_interrupt(self):
        self.assertEqual(self.verify(), 2)
        self.assertEqual(sum(len(p[1]) for p in self.patches), 174)
        self.assertEqual(215 - 174 - self.verify(), 39)

    def test_changed_abi_or_instruction_rejects(self):
        original = self.text
        for old, new in [('parm [eax]', 'parm [edx]'),
                         ('int 0x10', 'int 0x21'),
                         ('modify exact [eax]', 'modify exact [eax ebx]')]:
            with self.subTest(change=new):
                self.text = original.replace(old, new)
                with self.assertRaises(ValueError): self.verify()
        self.text = original

    def test_extra_body_or_helper_call_rejects(self):
        original = self.text
        for extra in ['\n#pragma aux extra = "nop";\n',
                      '\nvoid extra(void) {cache_text_mode(3);}\n']:
            self.text = original + extra
            with self.assertRaises(ValueError): self.verify()

    def test_moved_or_changed_opcode_rejects(self):
        self.payload[13] = 0
        with self.assertRaises(ValueError): self.verify()
        self.payload[12:14] = b'\xcd\x10'
        with self.assertRaises(ValueError): self.verify()

    def test_changed_guard_or_operand_mask_rejects(self):
        a, b, c, d, e = self.patches[0]
        self.patches[0] = (a, b + b'\0', c, d, e)
        with self.assertRaises(ValueError): self.verify()
        self.patches[0] = (a, b, {0: 0}, d, e)
        with self.assertRaises(ValueError): self.verify()

    def test_missing_guard_or_changed_position_rejects(self):
        self.payload[5] ^= 1
        with self.assertRaises(ValueError): self.verify()
        self.patches.pop()
        with self.assertRaises(ValueError): self.verify()


if __name__ == '__main__':
    unittest.main()
