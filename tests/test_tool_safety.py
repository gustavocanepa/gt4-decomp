"""Focused regressions for independent tool fixes."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools" / "oracle"))
import swarm
import permute
import orc_core


class ToolSafetyTests(unittest.TestCase):
    def test_swarm_replaces_from_destination_directory(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "build").mkdir()
            (root / "src").mkdir()
            source = root / "build" / "candidate.c"
            dest = root / "src" / "function.c"
            source.write_text("new")
            dest.write_text("old")
            actual_replace = os.replace
            def same_dir_replace(a, b):
                self.assertEqual(Path(a).parent, Path(b).parent)
                self.assertEqual(dest.read_text(), "old")
                return actual_replace(a, b)
            with patch.object(swarm.os, "replace", side_effect=same_dir_replace):
                swarm.atomic_source_save(source, dest)
            self.assertEqual(dest.read_text(), "new")
            self.assertEqual(list(dest.parent.iterdir()), [dest])

    def test_swarm_cleans_temporary_on_failure(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            source, dest = root / "source", root / "destination"
            source.write_text("new")
            with patch.object(swarm.os, "replace", side_effect=OSError("simulated")):
                with self.assertRaises(OSError):
                    swarm.atomic_source_save(source, dest)
            self.assertFalse(dest.exists())
            self.assertEqual(list(root.iterdir()), [source])

    @unittest.skipIf(sys.platform == "win32", "permuter runs under Linux/WSL")
    def test_permuter_retains_lowest_score_under_pipefail(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            run, out = root / "run", root / "out"
            run.mkdir()
            out.mkdir()
            for i in [2] + list(range(10, 100)):
                p = run / ("output-%d-7" % i)
                p.mkdir()
                (p / "source.c").write_text(str(i))
            fragment = permute.RUN_SH.split("  # Consume the whole sorted list",1)[1].split('  echo "no better variant"; fi',1)[0]
            fragment = fragment.splitlines()[1:]
            fragment = "\n".join(fragment).replace("{src_dir}", str(out))
            command = 'set -eo pipefail\ndir="$1"\n' + fragment
            subprocess.run(["bash", "-c", command, "bash", str(run)], check=True, capture_output=True)
            self.assertEqual((out / "best.c").read_text(), "2")

    def test_assembler_explicit_flags_and_spaced_path(self):
        self.assertEqual(orc_core.assembler_argv("/bin/as -G0 -mabi=eabi", [], "x")[:3],
                         ["/bin/as", "-G0", "-mabi=eabi"])
        self.assertNotIn("-march=r5900", orc_core.assembler_argv("/bin/as -G0", [], "x"))
        with tempfile.TemporaryDirectory() as d:
            executable = Path(d) / "assembler with spaces"
            executable.touch()
            args = orc_core.assembler_argv(str(executable), [], "x")
            self.assertEqual(args[0], str(executable))
            self.assertIn("-march=r5900", args)
        self.assertEqual(orc_core.assembler_argv(None, ["gcc"], "x")[0:3],
                         ["gcc", "-c", "-Wa,-al=x.lst"])


if __name__ == "__main__":
    unittest.main()
