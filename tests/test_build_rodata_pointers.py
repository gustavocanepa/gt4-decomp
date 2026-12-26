"""A constant that points to a named function is placed only where the original holds that very
address: a pointer-to-member constant such as func_0057A680's."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build


class RodataPointerTests(unittest.TestCase):
    address = 0x00500000        # the function
    data_address = 0x00600000   # start of the original's data
    constant_address = 0x00600120
    method = 0x00500800         # the function the constant points to

    def place(self, *, original_target=None, resolved="method", symbol="func_00500800", kind="R_MIPS_32",
              addend=0, offset=4, section=".rodata"):
        code = struct.pack("<II", 0x3C020000, 0x24420000)  # lui v0,%hi(.rodata); addiu v0,v0,%lo
        original = struct.pack("<II", 0x3C020060, 0x24420120) + bytes(0x1000)
        rodata = struct.pack("<II", 0xFFFF0000, addend)
        data = bytearray(0x1000)
        target = self.method if original_target is None else original_target
        struct.pack_into("<II", data, self.constant_address - self.data_address, 0xFFFF0000, target)
        relocs = {0: (build.match.R_MIPS_HI16, ".rodata"), 4: (build.match.R_MIPS_LO16, ".rodata")}
        dump = f"@ func_{self.address:08X}.o\n{offset:08x} {kind}         {symbol}\n"
        names = {symbol: self.method if resolved == "method" else resolved}
        with tempfile.TemporaryDirectory() as directory, \
             patch.object(build, "OUT", directory), \
             patch.object(build, "wsl", side_effect=["", dump]), \
             patch.object(build, "elf_section", return_value=rodata), \
             patch.object(build.match, "read_object", return_value=(code, relocs, [])):
            return build.place_rodata([self.address], self.data_address, bytes(data), original,
                                      self.address, section=section, resolve=names.get)

    def test_pointer_to_the_original_function_is_placed(self):
        self.assertEqual(self.place(), {self.address: self.constant_address})

    def test_pointer_to_another_function_is_refused(self):
        self.assertEqual(self.place(original_target=0x00500900), {})

    def test_symbol_without_an_address_is_refused(self):
        self.assertEqual(self.place(resolved=None), {})

    def test_pointer_outside_the_code_is_refused(self):
        self.assertEqual(self.place(resolved=0x00600400, original_target=0x00600400), {})

    def test_pointer_to_another_section_is_refused(self):
        self.assertEqual(self.place(symbol=".data"), {})

    def test_data_symbol_inside_text_is_refused(self):
        self.assertEqual(self.place(symbol="D_00500800"), {})

    def test_named_pointer_with_nonzero_addend_is_refused(self):
        self.assertEqual(self.place(addend=4, original_target=self.method + 4), {})

    def test_relocation_outside_section_is_refused(self):
        self.assertEqual(self.place(offset=8), {})

    def test_named_pointer_in_exception_table_is_refused(self):
        self.assertEqual(self.place(section=".gcc_except_table"), {})

    def test_other_relocation_kinds_are_refused(self):
        self.assertEqual(self.place(kind="R_MIPS_26"), {})


if __name__ == "__main__":
    unittest.main()
