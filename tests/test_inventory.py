"""Data splits are retained as byte boundaries, not counted as functions."""
import sys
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


if __name__ == "__main__":
    unittest.main()
