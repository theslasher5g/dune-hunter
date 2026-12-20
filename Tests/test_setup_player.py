"""Exercise the setup entry point without an Unreal installation."""

import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


class EngineVersionTest(unittest.TestCase):
    def run_setup(self, association, minor):
        with tempfile.TemporaryDirectory(prefix="Dune Hunter ") as directory:
            root = Path(directory)
            project = root / "Project"
            tools = project / "Tools"
            tools.mkdir(parents=True)
            script = tools / "setup_player.py"
            shutil.copy2(Path(__file__).resolve().parents[1] / "Tools/setup_player.py", script)
            descriptor = project / "DuneHunter.uproject"
            contents = json.dumps({"EngineAssociation": association})
            descriptor.write_text(contents, encoding="utf-8")
            engine = root / "UE Installation"
            build = engine / "Engine/Build"
            build.mkdir(parents=True)
            (build / "Build.version").write_text(json.dumps({
                "MajorVersion": 5, "MinorVersion": minor, "PatchVersion": 0,
            }), encoding="utf-8")
            result = subprocess.run([sys.executable, str(script), str(engine)],
                                    capture_output=True, text=True)
            self.assertEqual(descriptor.read_text(encoding="utf-8"), contents)
            return result

    def test_guid_association_accepts_installed_59(self):
        result = self.run_setup("{CA205326-4E0D-85B7-0C10-95B6E96681CE}", 9)
        self.assertIn("UE 5.9.0", result.stdout)
        # No template exists in the fixture. Reaching this stage proves the version check passed.
        self.assertIn("No unpacked template found", result.stderr)
        self.assertNotIn("Expected UE", result.stderr)

    def test_numeric_association_accepts_installed_59(self):
        result = self.run_setup("5.9", 9)
        self.assertIn("No unpacked template found", result.stderr)

    def test_guid_does_not_bypass_required_version(self):
        result = self.run_setup("{CA205326-4E0D-85B7-0C10-95B6E96681CE}", 8)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Expected UE 5.9, found 5.8.", result.stderr)
        self.assertNotIn("No unpacked template found", result.stderr)


if __name__ == "__main__":
    unittest.main()
