from dataclasses import replace
import struct
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
import verify_control as control


# Frozen output of the C-only context under pinned Watcom 10.5.
PREFIX = bytes.fromhex(
    "5589e5535152565783ec0431d28955e8e8000000008d65ec5f5e5a595b5dc3905589e55231d2891500000000c7050000"
    "000001000000c7050000000002000000c7050000000003000000c7050000000004000000c7050000000005000000c705"
    "0000000006000000c7050000000007000000c7050000000008000000c7050000000009000000c705000000000a000000"
    "c705000000000b000000c705000000000c000000c705000000000d000000c705000000000e000000c705000000000f00"
    "0000c7050000000010000000c7050000000011000000c7050000000012000000c7050000000013000000c70500000000"
    "14000000c7050000000015000000c7050000000016000000c7050000000017000000c7050000000018000000c7050000"
    "000019000000c705000000001a000000c705000000001b000000c705000000001c000000c705000000001d000000c705"
    "000000001e000000c705000000001f000000c7050000000020000000c7050000000021000000c7050000000022000000"
    "c7050000000023000000c7050000000024000000c7050000000025000000c7050000000026000000c705000000002700"
    "0000c7050000000028000000c7050000000029000000c705000000002a000000c705000000002b000000c70500000000"
    "2c000000c705000000002d000000c705000000002e000000c705000000002f000000c7050000000030000000c7050000"
    "000031000000c7050000000032000000c7050000000033000000c7050000000034000000c7050000000035000000c705"
    "0000000036000000c7050000000037000000c7050000000038000000c7050000000039000000c705000000003a000000"
    "c705000000003b000000c705000000003c000000c705000000003d000000c705000000003e000000c705000000003f00"
    "00008d65fc5a5dc3"
)
BRANCHES = ((25, 0x8f), (38, 0x84), (62, 0x8d), (115, 0x8f),
            (657, 0x8e), (674, 0x8c), (1856, 0x8c),
            (2724, 0x8c), (2823, 0x8d))


class InputTimerContextTests(unittest.TestCase):
    def fixture(self):
        code = bytearray(PREFIX + bytes(3875))
        externals = [None, "shared_call_", "_prefix_memory", "test_call_"]
        def fix(offset, symbol, relative=False):
            return Fixup(segment=1, offset=offset, width=4, location=9,
                         relative=relative, frame=(1, 2), target=(2, symbol),
                         displacement=0)
        fixes = [fix(17, 1, True), fix(40, 2)]
        fixes += [fix(offset, 2) for offset in range(46, 667, 10)]
        for offset, opcode in BRANCHES:
            code[680 + offset:680 + offset + 2] = bytes((0x0f, opcode))
            struct.pack_into("<i", code, 680 + offset + 2, 21 - (680 + offset + 6))
        code[936] = 0xe8
        fixes.append(fix(937, 3, True))
        return (code, fixes, externals, [None, {"cls": "CODE"}],
                [(1, 0, "previous_frame_"), (1, 32, "prefix_gap_"),
                 (1, 680, "game_input_timer_")])

    def test_removes_context_and_links_all_nine_returns_to_original_restore(self):
        code, fixes, externals = control.split_input_timer_context(*self.fixture())
        self.assertEqual(len(code), 3875)
        self.assertEqual(len(fixes), 10)
        self.assertEqual(externals[-1], "timer_restore_")
        bindings = {"test_call_": (1, 0), "timer_restore_": (1, 0x1fa5)}
        with patch.dict(control.C_SYMBOL_BINDINGS, {"timer_context_test": bindings}):
            linked = control.link_c_span("timer_context_test", 0x12efc, code,
                                         fixes, externals, {})
        for offset, opcode in BRANCHES:
            with self.subTest(offset=offset):
                self.assertEqual(linked[offset:offset + 2], bytes((0x0f, opcode)))
                delta = struct.unpack_from("<i", linked, offset + 2)[0]
                self.assertEqual(0x12efc + offset + 6 + delta, 0x11fa5)
        self.assertEqual(0x12efc + 261 + struct.unpack_from("<i", linked, 257)[0],
                         0x10000)

    def test_rejects_changed_prefix_placement_bytes_and_relocation_identity(self):
        for kind in ("public", "bytes", "missing_fix", "symbol", "frame"):
            with self.subTest(kind=kind):
                args = self.fixture()
                if kind == "public": args[4][-1] = (1, 681, "game_input_timer_")
                elif kind == "bytes": args[0][21] ^= 1
                elif kind == "missing_fix": args[1].pop(0)
                elif kind == "symbol": args[1][0] = replace(args[1][0], target=(2, 2))
                else: args[1][0] = replace(args[1][0], frame=(1, 1))
                with self.assertRaises(ValueError):
                    control.split_input_timer_context(*args)

    def test_rejects_changed_branch_conditions_destinations_and_overlapping_fixups(self):
        for offset, _ in BRANCHES:
            for kind in ("opcode", "destination", "overlap"):
                with self.subTest(offset=offset, kind=kind):
                    args = self.fixture()
                    if kind == "opcode": args[0][680 + offset + 1] ^= 1
                    elif kind == "destination": args[0][680 + offset + 2] ^= 1
                    else: args[1].append(replace(args[1][-1], offset=680 + offset + 2))
                    with self.assertRaisesRegex(ValueError, "shared epilogue branch"):
                        control.split_input_timer_context(*args)

    def test_rejects_internal_reference_or_preexisting_restore_alias(self):
        for kind in ("internal", "alias"):
            with self.subTest(kind=kind):
                args = self.fixture()
                if kind == "internal": args[1][-1] = replace(args[1][-1], target=(0, 1))
                else: args[2].append("timer_restore_")
                with self.assertRaises(ValueError):
                    control.split_input_timer_context(*args)


if __name__ == "__main__":
    unittest.main()
