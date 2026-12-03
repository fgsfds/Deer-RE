"""Fail-closed attribution for allocache's two reference primitives."""
import unittest
from pathlib import Path
from code_attribution import (ALLOCACHE_GUARD_RANGES, ALLOCACHE_INLINE,
                              cache_allocation_inline_bytes)
from verify_control import C_CODE_PATCHES


class CacheAllocationAttributionTests(unittest.TestCase):
    def setUp(self):
        self.text = (Path(__file__).resolve().parents[1] / 'src/allocache.c').read_text()
        self.patches = list(C_CODE_PATCHES['allocache'])
        self.payload = bytearray(879)
        for (start, end), patch in zip(ALLOCACHE_GUARD_RANGES, self.patches):
            self.payload[start:end] = patch[1]
        for start, sequence in ALLOCACHE_INLINE:
            self.payload[start:start + len(sequence)] = sequence

    def verify(self):
        return cache_allocation_inline_bytes(self.text, self.payload, self.patches)

    def test_disjoint_primitives_count_exactly_63_bytes(self):
        self.assertEqual(self.verify(), 63)
        self.assertEqual(sum(len(p[1]) for p in self.patches), 655)
        self.assertEqual(len(self.payload) - 655 - self.verify(), 161)

    def test_changed_high_product_return_register_rejects(self):
        self.text = self.text.replace('value [edx]', 'value [eax]')
        with self.assertRaises(ValueError): self.verify()

    def test_changed_copy_clobber_rejects(self):
        self.text = self.text.replace('[eax ebx ecx edx esi edi]', '[ebx ecx esi edi]')
        with self.assertRaises(ValueError): self.verify()

    def test_added_inline_body_rejects(self):
        self.text += '\n#pragma aux extra = "nop";\n'
        with self.assertRaises(ValueError): self.verify()

    def test_extra_primitive_call_rejects(self):
        self.text += '\nvoid extra(void) {cache_high_product(1,2);}\n'
        with self.assertRaises(ValueError): self.verify()

    def test_changed_or_moved_inline_opcode_rejects(self):
        for off, sequence in ALLOCACHE_INLINE:
            with self.subTest(offset=off):
                saved = self.payload[:]
                self.payload[off] ^= 1
                with self.assertRaises(ValueError): self.verify()
                self.payload = saved
                self.payload[off:off+len(sequence)] = bytes(len(sequence))
                self.payload[off-1:off-1+len(sequence)] = sequence
                with self.assertRaises(ValueError): self.verify()
                self.payload = saved

    def test_changed_guard_length_or_relocation_mask_rejects(self):
        original = self.patches[0]
        self.patches[0] = (original[0], original[1] + b'\0', *original[2:])
        with self.assertRaises(ValueError): self.verify()
        self.patches[0] = (original[0], original[1], {0: 0}, *original[3:])
        with self.assertRaises(ValueError): self.verify()

    def test_moved_guard_or_missing_guard_rejects(self):
        self.payload[4] ^= 1
        with self.assertRaises(ValueError): self.verify()
        self.patches.pop()
        with self.assertRaises(ValueError): self.verify()


if __name__ == '__main__':
    unittest.main()
