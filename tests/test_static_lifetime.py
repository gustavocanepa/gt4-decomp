"""Cross-check reviewed names without requiring the disc or the EE compiler."""
import json
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import project
import symbols


class StaticLifetimeTests(unittest.TestCase):
    def test_virtual_destructors(self):
        classes = json.loads((ROOT / "config/classes.json").read_text())
        slots = {}
        for cls, info in classes.items():
            if info["vtables"]:
                for index, addr in enumerate(info["vtables"][0]["methods"]):
                    slots.setdefault(addr, []).append((cls, index))
        sources = project.sources()
        count = 0
        for addr, owners in slots.items():
            name = symbols.name_of(addr)
            if not name or not name.endswith("__dtor") or addr not in sources:
                continue
            if not any("__structor_" in alias for alias in symbols.names_of(addr)):
                continue
            self.assertEqual(len(owners), 1, name)
            self.assertEqual(name, owners[0][0] + "__dtor")
            self.assertEqual(Path(sources[addr]).stem, name)
            count += 1
        self.assertGreaterEqual(count, 460)

    def test_static_wrappers(self):
        dispatchers = {}
        for addr, path in project.sources().items():
            stem = Path(path).stem
            match = re.fullmatch(r"((?:adhoc|unit)Statics_([0-9A-F]{8}))__(dispatch|initialize|destroy)", stem)
            if not match:
                continue
            owner, tag, role = match.groups()
            roles = dispatchers.setdefault(owner, set())
            self.assertNotIn(role, roles)
            roles.add(role)
            self.assertEqual(symbols.address_of(stem), addr)
            if role == "dispatch":
                self.assertEqual(addr, int(tag, 16))
            else:
                mode = int(role == "initialize")
                self.assertRegex(Path(path).read_text(),
                                 rf"(?i)\b{owner}__dispatch\(\s*{mode}\s*,\s*(?:0xffff|65535)\s*\)")
        self.assertEqual(len(dispatchers), 370)
        self.assertEqual(sum("destroy" in v for v in dispatchers.values()), 320)
        for roles in dispatchers.values():
            self.assertTrue({"dispatch", "initialize"} <= roles)
