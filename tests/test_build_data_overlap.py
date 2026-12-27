"""Standalone source data can cover a duplicate function constant section."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build


class TypedOverlapTests(unittest.TestCase):
    def test_partial_overlaps_keep_the_complete_typed_objects(self):
        fun = (0x100, ".rodata", 0x2000)
        data = [(0x2000, ".data", 0x2000), (0x2010, ".data", 0x2010)]
        sizes = {(0x100, ".rodata"): 20, (0x2000, ".data"): 16, (0x2010, ".data"): 8}
        selected, dropped, shared = build.select_data_placements([fun], data, sizes, {fun})
        self.assertEqual(selected, data)
        self.assertEqual(dropped, [])
        self.assertEqual(shared, {fun})

    def test_uncovered_constant_keeps_function_priority(self):
        fun = (0x100, ".rodata", 0x2000)
        data = [(0x2000, ".data", 0x2000)]
        sizes = {(0x100, ".rodata"): 20, (0x2000, ".data"): 16}
        self.assertEqual(build.select_data_placements([fun], data, sizes, {fun}),
                         ([], data, set()))

    def test_blocked_covering_object_restores_function_priority(self):
        fun = (0x100, ".rodata", 0x2000)
        blocking = (0x200, ".gcc_except_table", 0x2018)
        data = [(0x2000, ".data", 0x2000)]
        sizes = {(0x100, ".rodata"): 16, (0x200, ".gcc_except_table"): 8,
                 (0x2000, ".data"): 32}
        self.assertEqual(build.select_data_placements([fun, blocking], data, sizes, {fun}),
                         ([], data, set()))

    def test_no_duplicate_count_for_overlapping_standalone_objects(self):
        fun = (0x100, ".rodata", 0x2004)
        data = [(0x2000, ".data", 0x2000), (0x2008, ".data", 0x2008)]
        sizes = {(0x100, ".rodata"): 8, (0x2000, ".data"): 16, (0x2008, ".data"): 8}
        self.assertEqual(build.select_data_placements([fun], data, sizes, {fun}),
                         ([data[0]], [data[1]], {fun}))
