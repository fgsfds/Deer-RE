from dataclasses import replace
import struct
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
from verify_control import C_CODE_PATCHES, apply_c_code_patches


class CopiedRelocationTests(unittest.TestCase):
    def fixture(self):
        operand = struct.pack('<i', 9)
        old = b'\xa1' + operand
        new = old + b'\x8b\x15' + operand
        fix = Fixup(segment=1, offset=1, width=4, location=9,
                    relative=False, frame=(1, 2), target=(2, 1), displacement=3)
        return (old, new, {1: 1}, {}, {7: 1}), fix

    def run_patch(self, mapping, fixes):
        with patch.dict(C_CODE_PATCHES, {'copy': (mapping,)}):
            return apply_c_code_patches('copy', mapping[0], fixes)

    def test_preserves_complete_identity_and_moves_following_operand(self):
        mapping, fix = self.fixture()
        suffix = replace(fix, offset=len(mapping[0]) + 1, target=(2, 2))
        with patch.dict(C_CODE_PATCHES, {'copy': (mapping,)}):
            code, fixes = apply_c_code_patches('copy', mapping[0] + b'\xb8' + bytes(4), [fix, suffix])
        self.assertEqual(code, mapping[1] + b'\xb8' + bytes(4))
        self.assertEqual(fixes, [fix, replace(suffix, offset=len(mapping[1]) + 1), replace(fix, offset=7)])

    def test_rejects_missing_ambiguous_or_unmapped_anchor(self):
        mapping, fix = self.fixture()
        for fixes in ([], [fix, fix]):
            with self.subTest(fixes=fixes), self.assertRaises(ValueError):
                self.run_patch(mapping, fixes)
        with self.assertRaises(ValueError):
            self.run_patch(mapping[:4] + ({7: 2},), [fix])

    def test_rejects_relative_internal_or_non_dword_source(self):
        mapping, fix = self.fixture()
        for change in ({'relative': True}, {'target': (0, 1)}, {'width': 2}, {'location': 13}):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'copied'):
                self.run_patch(mapping, [replace(fix, **change)])

    def test_rejects_changed_retained_and_copied_addends(self):
        mapping, fix = self.fixture()
        for site in (1, 7):
            altered = bytearray(mapping[1])
            altered[site] ^= 1
            with self.subTest(site=site), self.assertRaisesRegex(ValueError, 'copied'):
                self.run_patch((mapping[0], bytes(altered), *mapping[2:]), [fix])

    def test_rejects_overlapping_outside_and_duplicate_output_sites(self):
        mapping, fix = self.fixture()
        for copies in ({1: 1}, {2: 1}, {-1: 1}, {8: 1}, {7: 1, 8: 1}):
            with self.subTest(copies=copies), self.assertRaisesRegex(ValueError, 'copied'):
                self.run_patch(mapping[:4] + (copies,), [fix])

    def test_relocation_at_guard_start_is_explicitly_mapped(self):
        mapping, fix = self.fixture()
        operand = mapping[0][1:]
        with patch.dict(C_CODE_PATCHES, {'copy': ((operand, operand),)}):
            with self.assertRaisesRegex(ValueError, 'overlaps relocation'):
                apply_c_code_patches('copy', operand, [replace(fix, offset=0)])

    def test_rejects_input_anchor_and_retained_output_outside_guard(self):
        mapping, fix = self.fixture()
        outside_input = (mapping[0], mapping[1], {-4: 1}, {}, {7: -4})
        with self.assertRaisesRegex(ValueError, 'copied'):
            self.run_patch(outside_input, [replace(fix, offset=-4)])
        outside_output = (mapping[0], mapping[1], {1: -4}, {}, {7: 1})
        with self.assertRaisesRegex(ValueError, 'copied'):
            self.run_patch(outside_output, [fix])


if __name__ == '__main__':
    unittest.main()
