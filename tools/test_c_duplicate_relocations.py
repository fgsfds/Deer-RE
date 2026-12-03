from dataclasses import replace
import struct
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
from verify_control import C_CODE_PATCHES, apply_c_code_patches


class DuplicateRelocationTests(unittest.TestCase):
    def fixture(self):
        operand = struct.pack('<i', 9)
        old = b'\xb8' + operand + b'\xba' + operand
        new = b'\xb8' + operand
        fix = Fixup(segment=1, offset=1, width=4, location=9,
                    relative=False, frame=(1, 2), target=(2, 1), displacement=0)
        return (old, new, {1: 1}, {6: 1}), [fix, replace(fix, offset=6)]

    def test_removes_only_the_explicit_identical_duplicate(self):
        mapping, fixes = self.fixture()
        with patch.dict(C_CODE_PATCHES, {'duplicate': (mapping,)}):
            code, result = apply_c_code_patches('duplicate', mapping[0], fixes)
        self.assertEqual(code, mapping[1])
        self.assertEqual(result, fixes[:1])

    def test_rejects_changed_target_frame_displacement_kind_and_addend(self):
        for change in ({'target': (2, 2)}, {'frame': (0, 1)}, {'displacement': 4},
                       {'relative': True}, {'location': 13}, {'width': 2}):
            with self.subTest(change=change):
                mapping, fixes = self.fixture()
                fixes[1] = replace(fixes[1], **change)
                with patch.dict(C_CODE_PATCHES, {'duplicate': (mapping,)}):
                    with self.assertRaisesRegex(ValueError, 'identity differs'):
                        apply_c_code_patches('duplicate', mapping[0], fixes)
        mapping, fixes = self.fixture()
        altered = mapping[0][:-4] + struct.pack('<i', 10)
        mapping = (altered,) + mapping[1:]
        with patch.dict(C_CODE_PATCHES, {'duplicate': (mapping,)}):
            with self.assertRaisesRegex(ValueError, 'identity differs'):
                apply_c_code_patches('duplicate', altered, fixes)

    def test_requires_a_unique_retained_anchor(self):
        mapping, fixes = self.fixture()
        with patch.dict(C_CODE_PATCHES, {'duplicate': (mapping,)}):
            with self.assertRaisesRegex(ValueError, 'identity differs'):
                apply_c_code_patches('duplicate', mapping[0], fixes + fixes[:1])
        invalid = mapping[:3] + ({6: 2},)
        with patch.dict(C_CODE_PATCHES, {'duplicate': (invalid,)}):
            with self.assertRaisesRegex(ValueError, 'Invalid duplicate'):
                apply_c_code_patches('duplicate', invalid[0], fixes)

    def test_missing_declared_duplicate_is_rejected(self):
        mapping, fixes = self.fixture()
        with patch.dict(C_CODE_PATCHES, {'duplicate': (mapping,)}):
            with self.assertRaisesRegex(ValueError, 'Missing duplicate'):
                apply_c_code_patches('duplicate', mapping[0], fixes[:1])

    def test_owner_patch_keeps_the_write_and_removes_the_middle_count_read(self):
        mapping = next(p for p in C_CODE_PATCHES['xyz_sound'] if len(p) == 4)
        self.assertEqual(mapping[3], {45: 20})
        fixes = [Fixup(segment=1, offset=site, width=4, location=9,
                       relative=False, frame=(1, 2), target=(2, 1 if site in (20, 45, 64) else 2),
                       displacement=0) for site in (20, 45, 58, 64, 72)]
        with patch.dict(C_CODE_PATCHES, {'owner': (mapping,)}):
            result, adjusted = apply_c_code_patches('owner', mapping[0], fixes)
        self.assertEqual(result, mapping[1])
        self.assertEqual([fix.offset for fix in adjusted], [20, 58, 64, 51])
        for before, after in zip((fixes[0], *fixes[2:]), adjusted):
            self.assertEqual(replace(before, offset=after.offset), after)


if __name__ == '__main__':
    unittest.main()
