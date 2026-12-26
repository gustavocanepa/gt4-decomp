"""Data splits are retained as byte boundaries, not counted as functions."""
import sys
import struct
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import inventory


def entry(addr, data=False, instruction=".word 0x00001000"):
    kind = "dlabel" if data else "glabel"
    close = "enddlabel" if data else "endlabel"
    return (4, [f"{kind} func_{addr:08X}",
                f"    /* 000000 {addr:08X} 00100000 */ {instruction}",
                f"{close} func_{addr:08X}"])


class InventoryRowsTests(unittest.TestCase):
    def test_data_split_is_not_counted_but_remains_a_boundary(self):
        funcs = {0x1000: entry(0x1000), 0x1010: entry(0x1010, True),
                 0x1020: entry(0x1020)}
        self.assertEqual(list(inventory.inventory_rows(funcs, 0x1030, {}, {0x1010})),
                         [("0x00001000", 0x10, 0), ("0x00001020", 0x10, 0)])

    def test_data_split_with_a_direct_call_stays_ambiguous(self):
        funcs = {0x1010: entry(0x1010, True)}
        self.assertEqual(list(inventory.inventory_rows(funcs, 0x1020, {0x1010: 1}, {0x1010})),
                         [("0x00001010", 0x10, 1)])

    def test_word_data_labels_alone_do_not_exclude_code(self):
        funcs = {0x1010: entry(0x1010, True)}
        self.assertEqual(list(inventory.inventory_rows(funcs, 0x1020, {})),
                         [("0x00001010", 0x10, 0)])

    def test_mixed_or_ambiguous_labels_are_retained(self):
        for lines in (entry(0x1010, True, "jr $31")[1],
                      entry(0x1010, False)[1],
                      entry(0x1010, True)[1] + ["glabel func_00001014"],
                      entry(0x1010, True)[1][:-1]):
            with self.subTest(lines=lines):
                self.assertFalse(inventory.data_only_splat_entry(0x1010, lines))

    def test_explicit_word_data_requires_at_least_one_word(self):
        self.assertFalse(inventory.data_only_splat_entry(
            0x1010, ["dlabel func_00001010", "enddlabel func_00001010"]))


class InternalCaseTests(unittest.TestCase):
    def setUp(self):
        self.parent, self.case, self.end = 0x1000, 0x1010, 0x1020
        self.table = 0x2000
        self.funcs = {self.parent: (0x10, ["lui $3, %hi(jtbl_00002000)"]),
                      self.case: entry(self.case, False, "jr $31"),
                      self.end: entry(self.end, False)}
        self.entries = [(self.case, self.parent, self.end, self.table, 2)]
        self.code = bytes(0x30)
        self.data = struct.pack("<2I", self.parent + 8, self.case)

    def check(self, sections=None, code=None, calls=None, sources=None, funcs=None):
        return inventory.verified_internal_splits(
            self.funcs if funcs is None else funcs, self.entries,
            [(self.parent, self.code), (self.table, self.data)] if sections is None else sections,
            self.parent, self.code if code is None else code,
            {} if calls is None else calls,
            {self.parent} if sources is None else sources)

    def test_only_verified_case_is_removed_and_parent_span_joins(self):
        verified = self.check()
        self.assertEqual(verified, {self.case})
        self.assertEqual(list(inventory.inventory_rows(self.funcs, 0x1030, {}, internal=verified)),
                         [("0x00001000", 0x20, 0), ("0x00001020", 0x10, 0)])

    def test_external_reference_or_independent_entry_rejected(self):
        with self.assertRaises(ValueError):
            self.check(sections=[(self.parent, self.code), (self.table, self.data),
                                 (0x2100, struct.pack("<I", self.case))])
        with self.assertRaises(ValueError):
            self.check(calls={self.case: 1})
        with self.assertRaises(ValueError):
            self.check(sources={self.parent, self.case})
        # The next independent function directly jumps to the supposed case.
        outside = self.code[:0x20] + struct.pack("<I", 0x08000000 | (self.case >> 2)) + bytes(12)
        with self.assertRaises(ValueError):
            self.check(code=outside)

    def test_missing_table_proof_rejected(self):
        with self.assertRaises(ValueError):
            self.check(sections=[(self.parent, self.code), (self.table, struct.pack("<2I", 0x3000, self.case))])
        funcs = dict(self.funcs)
        funcs[self.parent] = (0x10, ["lui $3, %hi(D_00002000)"])
        with self.assertRaises(ValueError):
            self.check(funcs=funcs)
        funcs = dict(self.funcs)
        funcs[0x1014] = entry(0x1014, False)
        with self.assertRaises(ValueError):
            self.check(funcs=funcs)


class ExceptionFunctionTests(unittest.TestCase):
    def setUp(self):
        self.funcs = {0x1000: entry(0x1000), 0x1020: entry(0x1020)}
        self.entries = [(0x1000, 0x1010, 0x1020, 0x2010, 0x2020, "known_child")]
        cie = struct.pack("<II", 12, 0) + b"\x01eh\x00" + bytes(4)
        self.frames = cie + struct.pack("<4I", 12, 0x14, 0x1000, 12)
        self.frames += struct.pack("<4I", 12, 0x24, 0x1010, 12)
        self.text = bytes(0x30)

    def check(self, frames=None, text=None, funcs=None, resolve=None):
        return inventory.verified_eh_splits(
            self.funcs if funcs is None else funcs, self.entries,
            [(0x2000, self.frames if frames is None else frames)], 0x1000,
            self.text if text is None else text, {0x1000},
            resolve=(lambda name: 0x1010) if resolve is None else resolve)

    def test_independent_fde_adds_one_boundary(self):
        additional = self.check()
        self.assertEqual(additional, {0x1010})
        self.assertEqual(list(inventory.inventory_rows(
            self.funcs, 0x1030, {}, additional=additional)),
            [("0x00001000", 16, 0), ("0x00001010", 16, 0), ("0x00001020", 16, 0)])

    def test_reject_stale_fde_and_nonpadding_gap(self):
        for bad in (self.frames[:-4], self.frames[:44] + struct.pack("<I", 8),
                    self.frames[:36] + struct.pack("<I", 0) + self.frames[40:]):
            with self.subTest(frames=bad), self.assertRaises(ValueError):
                self.check(frames=bad)
        with self.assertRaises(ValueError):
            self.check(text=self.text[:12] + b"\x01" + self.text[13:])
        with self.assertRaises(ValueError):
            self.check(resolve=lambda name: 0x1000)
        with self.assertRaises(ValueError):
            self.check(funcs={**self.funcs, 0x1010: entry(0x1010)})


if __name__ == "__main__":
    unittest.main()
