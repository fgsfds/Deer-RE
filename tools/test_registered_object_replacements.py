import unittest
from link_enginera import Module, split_registered_code

class RegisteredObjectReplacementTests(unittest.TestCase):
    def setUp(self):
        self.module = Module('test', '', 1, 0x20000, 24)
        self.code = bytes(range(24))
        self.fixups = {0x20004: (7, 0, 3, 16), 0x20014: (7, 0, 3, 32)}

    def split(self, rows):
        return split_registered_code(self.module, self.code, self.fixups, rows)

    def test_repository_c_sources_have_registered_spans(self):
        from rdh import ROOT
        from verify_control import CODE
        registered = {name for name, _, _, _ in CODE}
        source_names = {path.stem for path in (ROOT / "src").glob("*.c")}
        self.assertEqual(source_names - registered, set())

    def test_replacement_keeps_only_disjoint_pinned_code_and_sites(self):
        rows = [('first', 0x20000, 8, {0x20004: self.fixups[0x20004]}),
                ('last', 0x20014, 4, {0x20014: self.fixups[0x20014]})]
        pieces, sites = self.split(rows)
        self.assertEqual(pieces, [(0x20008, self.code[8:20])])
        self.assertEqual(sites, {})
        self.assertEqual(self.fixups[0x20004], (7, 0, 3, 16))

    def test_unrelated_spans_do_not_change_module(self):
        self.assertEqual(self.split([('elsewhere', 0x30000, 8, {})]),
                         ([(0x20000, self.code)], self.fixups))

    def test_adjacent_replacements_do_not_duplicate_bytes(self):
        rows = [('left', 0x20000, 8, {0x20004: self.fixups[0x20004]}),
                ('right', 0x20008, 4, {})]
        self.assertEqual(self.split(rows)[0], [(0x2000c, self.code[12:])])

    def test_cross_module_replacement_rejects(self):
        with self.assertRaisesRegex(ValueError, 'boundary'):
            self.split([('crossing', 0x1ffff, 4, {})])

    def test_overlapping_replacements_reject(self):
        rows = [('left', 0x20008, 8, {}), ('right', 0x2000c, 4, {})]
        with self.assertRaisesRegex(ValueError, 'Overlapping'):
            self.split(rows)

    def test_missing_or_changed_relocation_identity_rejects(self):
        for declared in [{}, {0x20004: (7, 0, 3, 17)}]:
            with self.subTest(declared=declared):
                with self.assertRaisesRegex(ValueError, 'identities'):
                    self.split([('bad', 0x20000, 8, declared)])

    def test_relocation_crossing_replacement_edge_rejects(self):
        with self.assertRaisesRegex(ValueError, 'splits'):
            self.split([('cut', 0x20005, 4, {})])

if __name__ == '__main__':
    unittest.main()
