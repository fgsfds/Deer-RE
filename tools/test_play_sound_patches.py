from dataclasses import replace
import struct
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
from verify_control import C_CODE_PATCHES, apply_c_code_patches


class PlaybackPitchPatchTests(unittest.TestCase):
    def fixture(self):
        pitch_patch = C_CODE_PATCHES['play_sound'][8]
        old = pitch_patch[0]
        offsets = (12, 22, 55, 79)
        fixes = [Fixup(segment=1, offset=site, width=4, location=9,
                       relative=i >= 2, frame=(1, 2), target=(2, i + 1), displacement=i)
                 for i, site in enumerate(offsets)]
        fixes.append(replace(fixes[-1], offset=len(old), target=(2, 5)))
        return pitch_patch, old + bytes(4), fixes

    def test_pitch_operands_and_both_relative_calls_keep_identity(self):
        pitch_patch, code, fixes = self.fixture()
        with patch.dict(C_CODE_PATCHES, {'play_sound': (pitch_patch,)}):
            result, adjusted = apply_c_code_patches('play_sound', code, fixes)
        self.assertEqual(len(result), len(code) - 8)
        self.assertEqual([fix.offset for fix in adjusted[:-1]], [12, 22, 58, 78])
        self.assertEqual(adjusted[-1].offset, fixes[-1].offset - 8)
        for before, after in zip(fixes, adjusted):
            self.assertEqual(replace(before, offset=after.offset), after)

    def test_unmapped_or_duplicate_pitch_input_is_rejected(self):
        pitch_patch, code, fixes = self.fixture()
        with patch.dict(C_CODE_PATCHES, {'play_sound': (pitch_patch,)}):
            with self.assertRaisesRegex(ValueError, 'overlaps relocation'):
                apply_c_code_patches('play_sound', code, [replace(fixes[0], offset=1)])
            with self.assertRaisesRegex(ValueError, 'Expected one'):
                apply_c_code_patches('play_sound', code + code, [])
            changed = bytearray(code)
            changed[0] ^= 1
            with self.assertRaisesRegex(ValueError, 'Expected one'):
                apply_c_code_patches('play_sound', changed, [])

    def test_seven_crossing_branches_follow_the_contraction(self):
        for old, new in C_CODE_PATCHES['play_sound'][1:8]:
            self.assertEqual(struct.unpack('<i', new[-4:])[0],
                             struct.unpack('<i', old[-4:])[0] - 8)


if __name__ == '__main__':
    unittest.main()
