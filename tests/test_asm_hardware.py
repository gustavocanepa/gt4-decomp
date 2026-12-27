"""The hardware helpers are restricted to the addresses that contain their sequence."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import asm_policy

WAIT = "WaitDmacCondition();"
START = "StartPerformanceCounters(0x8003783E);"


class HardwarePolicyTests(unittest.TestCase):
    def test_exact_scope(self):
        self.assertEqual(asm_policy.hardware_helpers(), {
            (0x00562820, "WaitDmacCondition"),
            (0x00568248, "WaitDmacCondition"),
            (0x004A03C0, "StartPerformanceCounters"),
        })
        for addr in (0x00562820, 0x00568248):
            self.assertEqual(asm_policy.violations(WAIT, addr), [])
            self.assertTrue(asm_policy.violations(START, addr))
        self.assertEqual(asm_policy.violations(START, 0x004A03C0), [])
        self.assertTrue(asm_policy.violations(WAIT, 0x004A03C0))

    def test_refused_elsewhere(self):
        for addr in (None, -1, 0x004AB430, 0x004A0738, 0x003B8530):
            self.assertTrue(asm_policy.violations(WAIT, addr))
            self.assertTrue(asm_policy.violations(START, addr))

    def test_no_other_multi_instruction_asm(self):
        for addr in (0x00562820, 0x00568248, 0x004A03C0):
            for text in ("1: nop\\nbc0f 1b\\nnop", "mtps %0, 0\\nsync.p", "nop; nop"):
                src = f'{WAIT if addr != 0x004A03C0 else START} __asm__ volatile("{text}");'
                self.assertTrue(asm_policy.violations(src, addr))

    def test_other_limits_still_apply(self):
        for addr in (0x00562820, 0x00568248, 0x004A03C0):
            self.assertTrue(asm_policy.violations('__asm__("addiu %0, %0, 1"); ' * 3, addr))
            self.assertTrue(asm_policy.violations('register int n asm("$16");', addr))

    def test_helper_bodies(self):
        header = Path(asm_policy.ROOT, "include", "ee_hardware.h").read_text()
        bodies = [[i.strip() for i in t.split("\\n")] for t in asm_policy.statements(header)]
        self.assertEqual(bodies, [
            [".set noreorder", "1: nop", "nop", "nop", "nop", "nop", "bc0f 1b", "nop", "nop",
             ".set reorder"],
            ["mtps $0, 0", "sync.p", "mtpc $0, 0", "mtpc $0, 1", "mtps %0, 0", "sync.p"],
        ])


if __name__ == "__main__":
    unittest.main()
