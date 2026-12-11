"""The ERX GP helper exception is restricted to the two approved routines."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import asm_policy


class Gp128PolicyTests(unittest.TestCase):
    def test_exact_scope(self):
        self.assertEqual(asm_policy.address_list("asm_gp128.txt"), {0x00587F88, 0x00588468})
        src = "Gp128 old = ReadGp128(); WriteGpPointer(p); RestoreGp128(old);"
        for addr in (0x00587F88, 0x00588468):
            self.assertEqual(asm_policy.violations(src, addr), [])
        for addr in (None, 0x00588878, 0x003B8530):
            self.assertTrue(asm_policy.violations(src, addr))

    def test_no_other_asm_exemption(self):
        src = 'ReadGp128(); __asm__("addiu %0, %0, 1"); ' * 3
        self.assertTrue(asm_policy.violations(src, 0x00587F88))
        self.assertTrue(asm_policy.violations('register int n asm("$16");', 0x00588468))
        self.assertTrue(asm_policy.violations('__asm__("por %0, $0, $28; nop");', 0x00588468))

    def test_direct_gp_por_not_exempted(self):
        src = '__asm__("por %0, $0, $28");'
        for addr in (0x00587F88, 0x00588468, 0x00588878, 0x003B8530):
            self.assertTrue(asm_policy.violations(src, addr))
        self.assertTrue(asm_policy.violations('__asm__("por $gp, $0, %0");', 0x00587F88))

    def test_shared_helpers_are_single_instructions(self):
        header = Path(asm_policy.ROOT, "include", "ee_kernel.h").read_text()
        section = header[header.index("typedef unsigned int Gp128"):]
        self.assertEqual(asm_policy.statements(section), [
            "por %0, $0, $28", "move $gp, %0", "por $28, $0, %0"
        ])


if __name__ == "__main__":
    unittest.main()
