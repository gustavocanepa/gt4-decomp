"""Verify the reviewed Adhoc names from the checked-in GT4 tables, without a disc."""
import json
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import symbols


class AdhocNameTests(unittest.TestCase):
    def test_operator_dispatch(self):
        # The dispatch table stores a symbol pointer followed by an EE member pointer.
        text = (ROOT / "data/words/0061/D_00619CA8.c").read_text().split("=", 1)[1]
        words = [int(x, 16) for x in re.findall(r"0x[0-9A-Fa-f]+", text)]
        self.assertEqual(len(words), 28 * 3)
        classes = json.loads((ROOT / "config/classes.json").read_text())
        family = {"hObject"}
        while True:
            children = {c for c, info in classes.items() if family.intersection(info["bases"])}
            if children <= family:
                break
            family.update(children)

        implementations = set()
        for i in range(0, len(words), 3):
            address, packed, offset = words[i:i + 3]
            slot = (packed >> 16) - 2
            self.assertEqual((slot, offset), (21 + i // 3, 4))
            symbol = symbols.name_of(address)
            self.assertTrue(symbol.startswith("HSymbol__OP_"))
            method = symbol.split("__")[1].lower()
            for cls in family:
                addr = classes[cls]["vtables"][0]["methods"][slot]
                implementations.add(addr)
                name = symbols.name_of(addr)
                self.assertEqual(name.split("__")[-1], method, (cls, slot))
                self.assertEqual(symbols.address_of(name), addr)
                if cls == "hObject" or all(classes[b]["vtables"][0]["methods"][slot] != addr
                                           for b in classes[cls]["bases"] if b in family):
                    self.assertEqual(name, f"{cls}__{method}")
        self.assertEqual(len(implementations), 90)

    def test_gt4_operator_order(self):
        # The GT HD slot alignment misidentified these two global symbols.
        for addr, op in [(0x83F5C8, "NOT"), (0x83F5D8, "MOD"), (0x83F5E8, "ANDAND"),
                         (0x83F7F8, "OROR"), (0x83F5F0, "CALL")]:
            self.assertEqual(symbols.address_of("HSymbol__OP_" + op), addr)
        for slot, op in enumerate(("gt", "ge", "lt", "le", "not", "oror", "andand"), 29):
            for cls in ("hInt", "hFloat"):
                old = f"{cls}__virtual_{slot}"
                self.assertEqual(symbols.name_of(symbols.address_of(old)), f"{cls}__op_{op}")

    def test_registered_callbacks(self):
        # Each translation unit initializes its own copy of the built-in IDs.
        ids = {}
        assign = re.compile(r"\b(?:ctor|construct|id_ctor)\(\s*&(\w+)\s*,\s*(0x[\da-fA-F]+|\d+)\s*\)")
        for path in (ROOT / "src").rglob("*.cpp"):
            text = path.read_text(errors="replace")
            if "ctor(" not in text and "construct(" not in text:
                continue
            for name, value in assign.findall(text):
                address = symbols.address_of(name)
                if address is not None:
                    self.assertEqual(ids.setdefault(address, int(value, 0)), int(value, 0))

        owners = {"func_002EE208": "Array", "func_00309D00": "Object"}
        methods = {1: "op_ne", 18: "op_eq", 29: "op_elem", 34: "script_init",
                   35: "script_new", 41: "coerce", 50: "isInstanceOf"}
        # GT4 assigns these IDs in the order of the built-in string table.
        operators = ("NOT NE MOD AND ANDAND CALL MUL POW ADD PRE_INCREMENT UPLUS SUB "
                     "PRE_DECREMENT UMINUS DIV LT LSHIFT LE EQ GT GE RSHIFT "
                     "POST_INCREMENT POST_DECREMENT").split()
        expected_ids = dict(enumerate(operators))
        expected_ids.update({29: "ELEM", 30: "XOR", 69: "OR", 70: "OROR", 71: "INVERT"})
        for value, name in expected_ids.items():
            self.assertEqual(ids[symbols.address_of("HSymbol__OP_" + name)], value, name)

        callbacks = set()
        registrations = 0
        rows = (ROOT / "config/adhoc_methods.txt").read_text().splitlines()
        for row in rows:
            if row.startswith("#") or " global_" not in row:
                continue
            group, key, callback = row.split()
            addr = int(callback, 16)
            registrations += 1
            callbacks.add(addr)
            method = methods[ids[int(key[7:], 16)]]
            expected = f"{owners.get(group, group)}__{method}"
            if addr == 0x32AED0:
                self.assertEqual(method, "script_init")
                expected = "adhoc__emptyInitializer"
            self.assertEqual(symbols.name_of(addr), expected, row)
            self.assertEqual(symbols.address_of(f"{group}__{key}"), addr, row)
        self.assertEqual(registrations, 172)
        self.assertEqual(len(callbacks), 167)
