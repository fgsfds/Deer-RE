from dataclasses import replace
import struct
import unittest

from omf_fixups import Fixup
from verify_control import C_CODE_PATCHES, apply_c_code_patches


class PanningPatchTests(unittest.TestCase):
    def fixture(self):
        patches = C_CODE_PATCHES['pan_3d_sound']
        code = bytes(3).join(patch[0] for patch in patches)
        offset = code.index(patches[2][0])
        sites = [15, 34, 44, 54, 67, 81]
        fixes = [Fixup(segment=1, offset=offset + site, width=4, location=9,
                       relative=False, frame=(1, 2), target=(2, i + 1), displacement=i)
                 for i, site in enumerate(sites)]
        # The relative call following this region must move with the expansion.
        fixes.append(Fixup(segment=1, offset=len(code), width=4, location=9,
                           relative=True, frame=(1, 2), target=(2, 7), displacement=0))
        return code + bytes(4), fixes, offset

    def test_six_operands_keep_their_target_frame_and_displacement(self):
        code, fixes, offset = self.fixture()
        result, adjusted = apply_c_code_patches('pan_3d_sound', code, fixes)
        self.assertEqual(len(result), len(code) + 4)
        self.assertEqual([fix.offset for fix in adjusted[:-1]],
                         [offset + site for site in (17, 36, 46, 56, 69, 83)])
        self.assertEqual(adjusted[-1].offset, fixes[-1].offset + 4)
        for before, after in zip(fixes, adjusted):
            self.assertEqual(replace(before, offset=after.offset), after)

    def test_unmapped_operand_or_changed_input_is_rejected(self):
        code, fixes, offset = self.fixture()
        with self.assertRaisesRegex(ValueError, 'overlaps relocation'):
            apply_c_code_patches('pan_3d_sound', code,
                                 [replace(fixes[0], offset=offset + 2)])
        changed = bytearray(code)
        changed[offset] ^= 1
        with self.assertRaisesRegex(ValueError, 'Expected one'):
            apply_c_code_patches('pan_3d_sound', changed, fixes)
        with self.assertRaisesRegex(ValueError, 'Expected one'):
            apply_c_code_patches('pan_3d_sound', code + code, [])

    def test_crossing_branches_keep_their_logical_targets(self):
        patches = C_CODE_PATCHES['pan_3d_sound']
        # Both forward destinations are after the four-byte expansion.
        for index in (0, 1):
            old, new = patches[index]
            self.assertEqual(struct.unpack('<i', new[1:])[0],
                             struct.unpack('<i', old[1:])[0] + 4)
        # Both backward sources move four bytes; destinations stay before it.
        for index in (3, 4):
            old, new = patches[index]
            self.assertEqual(struct.unpack('<i', new[2:])[0] + 4,
                             struct.unpack('<i', old[2:])[0])


if __name__ == '__main__':
    unittest.main()
