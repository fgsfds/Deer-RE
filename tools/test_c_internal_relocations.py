import struct
import unittest

from omf_fixups import Fixup
from verify_control import link_c_span


class InternalCodeRelocationTests(unittest.TestCase):
    def relocation(self, relative=False, target_segment=1):
        return Fixup(segment=1, offset=0, width=4, location=9,
                     relative=relative, frame=(1, 2),
                     target=(0, target_segment), displacement=0)

    def test_absolute_target_uses_placed_segment_origin_once(self):
        expected = {0x20000: (7, 16, 1, 0x10008)}
        result = link_c_span("internal", 0x20000, struct.pack("<I", 8),
                             [self.relocation()], [None], expected)
        self.assertEqual(struct.unpack("<I", result)[0], 0x10008)

    def test_relative_target_resolves_without_loader_relocation(self):
        result = link_c_span("internal", 0x20000, struct.pack("<I", 8),
                             [self.relocation(relative=True)], [None], {})
        self.assertEqual(struct.unpack("<i", result)[0], 4)

    def test_other_segment_requires_explicit_binding(self):
        with self.assertRaisesRegex(ValueError, "Unsupported C target segment"):
            link_c_span("internal", 0x20000, bytes(4),
                        [self.relocation(target_segment=2)], [None], {})


if __name__ == "__main__":
    unittest.main()
