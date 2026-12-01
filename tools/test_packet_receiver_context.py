from dataclasses import replace
import unittest
from unittest.mock import patch

from omf_fixups import Fixup
import verify_control as control

PREFIX = bytes.fromhex("5589e55351525657bf0000000030e431f68825000000008b0d0000000083c1043b0d000000007e0de8000000003b0d000000007ff3803d000000000075438b0dfeffffffb67fc1f91088350000000085c97c28a1feffffffc1f81039c1740ebb0100000089fa89c8e8000000008b0c4dfeffffffc1f91085c97dd84683fe087c968d65ec5f5e5a595b5dc390")


class FrameSlotTests(unittest.TestCase):
    def test_swaps_slots_simultaneously_and_preserves_surrounding_code(self):
        a, b = bytes.fromhex("8b45e8"), bytes.fromhex("8b45e4")
        raw = b"abc" + a + b"def" + b + b"ghi" + a
        rules = ((a, b, 2), (b, a, 1))
        with patch.dict(control.C_FRAME_SLOT_PATCHES, {"test": rules}):
            result = control.apply_c_frame_slots("test", raw, [])
        self.assertEqual(result, b"abc" + b + b"def" + a + b"ghi" + b)

    def test_rejects_missing_or_additional_instruction_instances(self):
        old, new = bytes.fromhex("8b45e8"), bytes.fromhex("8b45e4")
        with patch.dict(control.C_FRAME_SLOT_PATCHES, {"test": ((old, new, 2),)}):
            for raw in (old, old * 3, old + bytes.fromhex("8b45e9")):
                with self.subTest(raw=raw.hex()):
                    with self.assertRaisesRegex(ValueError, "count differs"):
                        control.apply_c_frame_slots("test", raw, [])

    def test_rejects_register_opcode_immediate_or_size_changes_and_overlap(self):
        old = bytes.fromhex("f645e801")
        for new in ("f645e402", "f64de401", "f645e4", "f6450801"):
            with self.subTest(new=new):
                with patch.dict(control.C_FRAME_SLOT_PATCHES,
                                {"test": ((old, bytes.fromhex(new), 1),)}):
                    with self.assertRaisesRegex(ValueError, "Invalid"):
                        control.apply_c_frame_slots("test", old, [])
        old, new = bytes.fromhex("8b45e8"), bytes.fromhex("8b45e4")
        fix = Fixup(1, 1, 4, 9, False, (1, 2), (2, 1), 0)
        with patch.dict(control.C_FRAME_SLOT_PATCHES, {"test": ((old, new, 1),)}):
            with self.assertRaisesRegex(ValueError, "Overlapping"):
                control.apply_c_frame_slots("test", old + bytes(4), [fix])
        rules = ((bytes.fromhex("668945e8"), bytes.fromhex("668945e4"), 1),
                 (bytes.fromhex("8945e8"), bytes.fromhex("8945e4"), 1))
        with patch.dict(control.C_FRAME_SLOT_PATCHES, {"test": rules}):
            with self.assertRaisesRegex(ValueError, "Overlapping"):
                control.apply_c_frame_slots("test", bytes.fromhex("668945e8"), [])


class PacketReceiverContextTests(unittest.TestCase):
    def fixture(self):
        code = bytearray(PREFIX + bytes(3922))
        externals = [None]
        specs = [(9, "_packet_buffer", False), (19, "_ready2send", False),
                 (25, "_totalclock", False), (34, "_totalclock", False),
                 (41, "get_packets_", True), (47, "_totalclock", False),
                 (55, "_escape_pressed", False), (64, "_connecthead", False),
                 (75, "_packet_buffer", False), (84, "_local_player", False),
                 (105, "send_packet_", True), (112, "_connect_next", False)]
        fixes = []
        for offset, name, relative in specs:
            if name not in externals: externals.append(name)
            fixes.append(Fixup(1, offset, 4, 9, relative, (1, 2),
                               (2, externals.index(name)), 0))
        fixes.append(replace(fixes[0], offset=240))
        for offset, opcode in ((19, 0x7c), (43, 0x7e)):
            code[140 + offset:142 + offset] = bytes((opcode, (-11-offset-2) & 255))
        return (code, fixes, externals, [None, {"cls": "CODE"}],
                [(1, 0, "quit_wait_"), (1, 140, "get_packets_")])

    def test_discards_context_preserves_relocation_identity_and_short_return_target(self):
        args = self.fixture()
        body, fixes = control.split_packet_receiver_context(*args)
        self.assertEqual(len(body), 3922)
        self.assertEqual(fixes, [replace(args[1][-1], offset=100)])
        for offset in (19, 43):
            delta = int.from_bytes(body[offset+1:offset+2], "little", signed=True)
            self.assertEqual(0x11fb0 + offset + 2 + delta, 0x11fa5)

    def test_rejects_changed_context_publics_or_fixup_identity(self):
        for kind in ("bytes", "public", "fixup", "missing"):
            with self.subTest(kind=kind):
                args = self.fixture()
                if kind == "bytes": args[0][129] ^= 1
                elif kind == "public": args[4][1] = (1, 141, "get_packets_")
                elif kind == "fixup": args[1][0] = replace(args[1][0], relative=True)
                else: args[1].pop(0)
                with self.assertRaises(ValueError):
                    control.split_packet_receiver_context(*args)

    def test_rejects_changed_return_or_internal_body_target(self):
        for kind in ("opcode", "target", "internal"):
            with self.subTest(kind=kind):
                args = self.fixture()
                if kind == "opcode": args[0][159] ^= 1
                elif kind == "target": args[0][184] ^= 1
                else: args[1][-1] = replace(args[1][-1], target=(0, 1))
                with self.assertRaises(ValueError):
                    control.split_packet_receiver_context(*args)


if __name__ == "__main__":
    unittest.main()
