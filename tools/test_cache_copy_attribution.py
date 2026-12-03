import unittest
from code_attribution import cache_copy_inline_bytes

class CacheCopyAttributionTests(unittest.TestCase):
    def setUp(self):
        self.text = ('void cache_copy_dwords(const void *,void *,unsigned long);\n'
                     '#pragma aux cache_copy_dwords = "rep movsd" '
                     'parm [esi] [edi] [ecx] modify exact [ecx esi edi];\n'
                     'void example(void) {cache_copy_dwords(a,b,c);'
                     'cache_copy_dwords(d,e,f);}\n')
        self.payload = bytearray(307)
        self.payload[0xdb:0xdd] = bytes.fromhex('f3a5')
        output = bytearray(122)
        output[34:36] = bytes.fromhex('f3a5')
        self.patch = (b'original', bytes(output), {}, {}, {})

    def test_one_shared_inline_instruction_is_reclassified(self):
        self.assertEqual(cache_copy_inline_bytes(self.text, self.payload,
                                                [self.patch]), 2)

    def test_changed_instruction_rejects(self):
        with self.assertRaises(ValueError):
            cache_copy_inline_bytes(self.text.replace('rep movsd', 'rep movsb'),
                                    self.payload, [self.patch])

    def test_changed_call_count_rejects(self):
        with self.assertRaises(ValueError):
            cache_copy_inline_bytes(self.text.replace('cache_copy_dwords(d,e,f);', ''),
                                    self.payload, [self.patch])

    def test_moved_instruction_rejects(self):
        self.payload[0xdb:0xdd] = b'\0\0'
        self.payload[0xda:0xdc] = bytes.fromhex('f3a5')
        with self.assertRaises(ValueError):
            cache_copy_inline_bytes(self.text, self.payload, [self.patch])

    def test_missing_guarded_coverage_rejects(self):
        with self.assertRaises(ValueError):
            cache_copy_inline_bytes(self.text, self.payload, [])

    def test_relocation_bytes_cannot_count_as_instruction(self):
        patch = (self.patch[0], self.patch[1], {0: 33}, {}, {})
        with self.assertRaises(ValueError):
            cache_copy_inline_bytes(self.text, self.payload, [patch])

if __name__ == '__main__':
    unittest.main()
