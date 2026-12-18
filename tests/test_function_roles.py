"""Cross-check role names against the decomp sources without an executable."""
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import name_progress
import project
import symbols


class FunctionRoles(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.sources = {a: Path(path) for a, path in project.sources().items()}
        cls.roles = {}
        for line in Path(symbols.SYMBOL_ADDRS).read_text().splitlines():
            if "type:func reviewed source:" in line:
                m = re.fullmatch(r"(\w+) = 0x([0-9A-F]{8}); // type:func reviewed source:(\w+) rule:(\w+)", line)
                name, address, old, rule = m.groups()
                cls.roles[int(address, 16)] = name, old, rule

    def test_source_names_and_aliases(self):
        self.assertTrue(self.roles)
        seen = set()
        for addr, (name, old, _) in self.roles.items():
            self.assertNotIn(old, seen)
            seen.add(old)
            self.assertEqual(symbols.address_of(old), addr, old)
            self.assertEqual(symbols.address_of(name), addr, name)
            self.assertEqual(symbols.name_of(addr), name)
            self.assertEqual(self.sources[addr].stem, name)

    def test_cast_targets_and_handle_families(self):
        for addr, (name, _, rule) in self.roles.items():
            if rule == "cast" and name.endswith("__tryAssignHandle"):
                owner = name.split("__")[0]
                body = self.sources[addr].read_text()
                self.assertIn(owner + "__tf", body)
                self.assertIn("__dynamic_cast_2(", body)
                self.assertIn("RefCounter__retain(", body)
                self.assertIn("RefCounter__release(", body)
            if rule == "typedHandle":
                owner, op = name.split("Handle__")
                delta = {"initRetained": 0xD0, "copyRetained": 0xB8, "destroy": 0xA0}[op]
                target = addr + delta
                self.assertEqual(symbols.name_of(target), owner + "__tryAssignHandle")
                self.assertEqual(symbols.name_of(target - 0x48), owner + "__initHandleFromCast")
                self.assertIn(owner + "__tryAssignHandle(", self.sources[target - 0x48].read_text())

    def test_gcc_handle_relocations(self):
        # A local class tag can be the constructor's name. GCC encodes its
        # length and the full spelling in the symbol used at the call site.
        self.assertEqual(symbols.address_of("__28mCarFace__initHandleFromCastPv"), 0x00137DB8)
        self.assertEqual(symbols.address_of("_$_27RefHandle__destroy_00309378"), 0x00309378)

    def test_code_and_data_spellings(self):
        text = 'extern char D_005814F0[]; func_005814F0(); "func_005814F0"'
        named = symbols.rename_text(text)
        self.assertEqual(named, 'extern char D_005814F0[]; libstream__addressOfGlobal0x68AC2C(); "func_005814F0"')
        self.assertEqual(symbols.generic_text(named), text)

    def test_progress_excludes_numeric_slots(self):
        for name in ("func_005814F0", "Actor__virtual_13", "Actor__structor_0", "Actor__global_005814F0"):
            self.assertNotEqual(name_progress.category(name), "named")
        self.assertEqual(name_progress.category("Actor__tryAssignHandle"), "named")
