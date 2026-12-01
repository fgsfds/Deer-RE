from dataclasses import replace
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
from verify_control import C_CODE_PATCHES, apply_c_code_patches


class ViewportPatchTests(unittest.TestCase):
    def relocation(self, offset, target):
        return Fixup(segment=1, offset=offset, width=4, location=9,
                     relative=False, frame=(1, 2), target=(2, target), displacement=0)

    def test_all_five_viewport_operands_preserve_identity(self):
        expected_maps = ({4: 4}, {4: 4, 12: 15}, {1: 2}, {1: 2})
        mappings = [p for p in C_CODE_PATCHES['resize_view'] if len(p) > 2]
        self.assertEqual([p[2] for p in mappings], list(expected_maps))
        for index, mapping in enumerate(mappings):
            with self.subTest(index=index):
                old, new, offsets = mapping
                fixes = [self.relocation(site, i + 1) for i, site in enumerate(offsets)]
                with patch.dict(C_CODE_PATCHES, {'viewport': (mapping,)}):
                    result, adjusted = apply_c_code_patches('viewport', old, fixes)
                self.assertEqual(result, new)
                self.assertEqual([f.offset for f in adjusted], list(offsets.values()))
                for before, after in zip(fixes, adjusted):
                    self.assertEqual(replace(before, offset=after.offset), after)

    def test_cache_clear_expansion_cannot_hide_an_unmapped_operand(self):
        mapping = C_CODE_PATCHES['cache_needed_tiles'][0]
        old, new = mapping
        self.assertEqual(len(new) - len(old), 48)
        later = self.relocation(len(old), 1)
        with patch.dict(C_CODE_PATCHES, {'clear': (mapping,)}):
            result, adjusted = apply_c_code_patches('clear', old + bytes(4), [later])
            self.assertEqual(result, new + bytes(4))
            self.assertEqual(adjusted, [replace(later, offset=len(new))])
            with self.assertRaisesRegex(ValueError, 'overlaps relocation'):
                apply_c_code_patches('clear', old, [self.relocation(1, 1)])
            with self.assertRaisesRegex(ValueError, 'Expected one'):
                apply_c_code_patches('clear', old + old, [])


if __name__ == '__main__':
    unittest.main()
