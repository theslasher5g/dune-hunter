"""Build the editor and prepare the local Third Person template content."""

import argparse
import filecmp
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

PROJECT = Path(__file__).resolve().parents[1]
DESCRIPTOR = PROJECT / "DuneHunter.uproject"
# EngineAssociation can be a machine-local GUID for a registered installation.
# Keep the project's required version independent of that launcher identifier.
VERSION = "5.9"
SETUP_SCRIPT = PROJECT / "Tools/Scripts/setup_player_editor.py"


def find_template(root, supplied):
    templates = root / "Templates"
    candidates = [supplied] if supplied else [templates / "TP_ThirdPerson", templates / "TP_ThirdPersonBP"]
    for candidate in candidates:
        characters = candidate / "Content" / "Characters"
        if characters.is_dir() and any(characters.rglob("SKM_Quinn*.uasset")):
            return candidate / "Content"
    raise ValueError("No unpacked template found. Pass --template pointing to a fresh "
                     "Third Person project (variant None) made with this engine.")


def copy_template_content(source, destination):
    # Check the complete set before copying. Never replace an edited package.
    pending = []
    for path in source.rglob("*"):
        if path.relative_to(source).parts[0] not in {"Characters", "ThirdPerson", "Input", "LevelPrototyping"}:
            continue
        if path.suffix.lower() not in {".uasset", ".uexp", ".ubulk"} or not path.is_file():
            continue
        target = destination / path.relative_to(source)
        if target.exists():
            if not filecmp.cmp(path, target, shallow=False):
                raise ValueError(f"Different asset already exists: {target}")
        else:
            pending.append((path, target))
    for path, target in pending:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(path, target)
    print(f"Imported {len(pending)} template files.", flush=True)


def setup(root, template, rebuild=False):
    engine = root / "Engine"
    version = json.loads((engine / "Build/Build.version").read_text(encoding="utf-8-sig"))
    installed = f"{version['MajorVersion']}.{version['MinorVersion']}"
    if installed != VERSION:
        raise ValueError(f"Expected UE {VERSION}, found {installed}.")
    print(f"UE {installed}.{version['PatchVersion']}", flush=True)
    if sys.platform == "win32":
        platform = "Win64"
        build = engine / "Build/BatchFiles/Build.bat"
        editor = engine / "Binaries/Win64/UnrealEditor-Cmd.exe"
    elif sys.platform.startswith("linux"):
        platform = "Linux"
        build = engine / "Build/BatchFiles/Linux/Build.sh"
        editor = engine / "Binaries/Linux/UnrealEditor"
    else:
        raise ValueError("This setup supports Windows and Linux.")

    source = find_template(root, template)
    subprocess.run([str(build), "DuneHunterEditor", platform, "Development",
                    f"-Project={DESCRIPTOR}", "-WaitMutex"], check=True, cwd=PROJECT)
    copy_template_content(source, PROJECT / "Content")
    # Some editor errors return exit code zero. Require explicit completion.
    marker = PROJECT / "Saved/PlayerSetup.ok"
    marker.unlink(missing_ok=True)
    env = dict(os.environ, DH_SETUP_MARKER=str(marker), DH_REBUILD_DESERT="1" if rebuild else "0")
    subprocess.run([str(editor), str(DESCRIPTOR), "-run=pythonscript",
                    f"-script={SETUP_SCRIPT}", "-unattended", "-nosplash", "-nullrhi",
                    "-stdout", "-NoSound"], check=True, env=env, cwd=PROJECT)
    if not marker.is_file():
        raise RuntimeError("Player setup did not finish. Check Saved/Logs/DuneHunter.log.")
    print("Open DuneHunter.uproject and L_TatooTestmap, then press Play.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("engine_root", type=Path, help="UE installation containing Engine and Templates")
    parser.add_argument("--template", type=Path, help="Third Person project directory")
    parser.add_argument("--rebuild-desert", action="store_true", help="Replace tagged actors in the settlement")
    args = parser.parse_args()
    try:
        setup(args.engine_root.resolve(), args.template.resolve() if args.template else None, args.rebuild_desert)
    except (OSError, RuntimeError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
