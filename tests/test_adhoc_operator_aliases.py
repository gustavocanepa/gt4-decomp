"""Adhoc operator aliases come from GT4 dispatch data, not GT HD names."""
import json
from pathlib import Path
import re
import struct
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import symbols


SUFFIX = {
    "+": "add", "-": "sub", "*": "mul", "/": "div", "%": "mod", "**": "pow",
    "==": "eq", "!=": "ne", ">": "gt", ">=": "ge", "<": "lt", "<=": "le",
    "!": "not", "||": "oror", "&&": "andand", "-@": "uminus", "+@": "uplus",
    "++@": "pre_increment", "--@": "pre_decrement",
    "@++": "post_increment", "@--": "post_decrement",
    "&": "and", "|": "or", "^": "xor", "<<": "lshift", ">>": "rshift",
    "~": "invert", "[]": "elem",
}
ALIAS = re.compile(
    r"(?m)^([A-Za-z]\w*__op_\w+) = 0x([0-9A-F]{8}); // type:func adhoc-operator\n"
)


def values(path, pattern=r"0x([0-9a-fA-F]+)"):
    initializer = (ROOT / path).read_text().split("{", 1)[1].split("}", 1)[0]
    return [int(word, 16) for word in re.findall(pattern, initializer)]


def dispatch():
    init = (ROOT / "src/adhoc/unit_0030BA08/func_0030BB38.cpp").read_text()
    ids = {symbols.address_of(name): int(value, 16) for name, value in
           re.findall(r"ctor\(&([A-Za-z_]\w*), (0x[0-9a-f]+)\)", init)}
    assert set(ids.values()) == set(range(72))
    pairs = values("data/tables/0061/D_00619EC0.c", r"(?:0x|D_)([0-9a-fA-F]+)")[:144]
    assert pairs[1::2] == list(range(0x841C08, 0x841E48, 8))
    strings = {}
    for base, width in [(0x69E960, "I"), (0x69EA18, "B"), (0x69EA50, "I"),
                        (0x69EA58, "B"), (0x69EBD0, "I"), (0x69EBE0, "B")]:
        folder = "words" if width == "I" else "bytes"
        words = values(f"data/{folder}/0069/D_{base:08X}.c")
        blob = struct.pack(f"<{len(words)}{width}", *words)
        strings.update((base + offset, blob[offset:].split(b"\0", 1)[0].decode("ascii"))
                       for offset in range(0, len(blob), 8))
    slots = {}
    for address, member, vptr in zip(*[iter(values("data/words/0061/D_00619CA8.c"))] * 3):
        # EE member pointer: zero adjustment, virtual entry biased by two.
        slot = (member >> 16) - 2
        assert vptr == 4 and member & 0xFFFF == 0 and slot not in slots
        slots[slot] = SUFFIX[strings[pairs[ids[address] * 2]]]
    return slots


def proven_aliases(slots):
    classes = json.loads((ROOT / "config/classes.json").read_text())
    primary = {name: dict(enumerate(cls["vtables"][0]["methods"]))
               for name, cls in classes.items() if cls["vtables"]}

    def ancestors(name):
        seen = set()
        todo = list(classes[name]["bases"])
        while todo:
            base = todo.pop()
            if base not in seen:
                seen.add(base)
                todo.extend(classes.get(base, {}).get("bases", ()))
        return seen

    aliases = {}
    for name in classes:
        bases = ancestors(name)
        if name != "hObject" and "hObject" not in bases:
            continue
        for slot, operator in slots.items():
            address = primary.get(name, {}).get(slot)
            if address and not any(primary.get(base, {}).get(slot) == address for base in bases):
                aliases[f"{name}__op_{operator}"] = address
    return aliases


class AdhocOperatorAliases(unittest.TestCase):
    def test_aliases_are_distinct_implementations_in_the_operator_table(self):
        slots = dispatch()
        self.assertEqual(set(slots), set(range(21, 49)))
        self.assertEqual(set(slots.values()), set(SUFFIX.values()))
        expected = proven_aliases(slots)
        self.assertEqual(len(expected), 90)
        self.assertEqual(len(set(expected.values())), len(expected))
        rows = ALIAS.findall(Path(symbols.SYMBOL_ADDRS).read_text())
        self.assertEqual(len(rows), len(expected))
        self.assertEqual({name: int(address, 16) for name, address in rows}, expected)
        for name, address in expected.items():
            with self.subTest(name=name):
                self.assertEqual(symbols.address_of(name), address)
                self.assertEqual(symbols.kind_of(name), "func")
                self.assertIn(name, symbols._load().by_addr[address])

    def test_canonical_names_and_legacy_spellings_are_unchanged(self):
        current = symbols._build()
        original = ALIAS.sub("", Path(symbols.SYMBOL_ADDRS).read_text())
        with TemporaryDirectory() as tmp:
            baseline_path = Path(tmp) / "symbol_addrs.txt"
            baseline_path.write_text(original)
            with patch.object(symbols, "SYMBOL_ADDRS", str(baseline_path)):
                baseline = symbols._build()
        self.assertEqual(current.canonical, baseline.canonical)
        self.assertEqual(current.kinds, baseline.kinds)
        self.assertEqual({name: current.names.get(name) for name in baseline.names}, baseline.names)
