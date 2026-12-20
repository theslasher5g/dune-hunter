"""Check local asset imports and Blueprint appearance resolution without Unreal."""

from pathlib import Path
import tempfile
import unittest
from unittest.mock import MagicMock

from Tools.setup_player import copy_template_content
from Tools.Scripts.template_character import appearance


class TemplateContentTest(unittest.TestCase):
    def test_imports_character_blueprint_and_preserves_existing_assets(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source, destination = root / "Source", root / "Destination"
            paths = ["Characters/Meshes/SKM_Quinn.uasset",
                     "ThirdPerson/Blueprints/BP_ThirdPersonCharacter.uasset",
                     "ThirdPerson/Animations/ABP_Custom.uasset", "Input/IA_Move.uasset"]
            for name in paths + ["DuneHunter/DoNotImport.uasset"]:
                path = source / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(name.encode())
            copy_template_content(source, destination)
            copy_template_content(source, destination)
            self.assertTrue(all((destination / name).is_file() for name in paths))
            self.assertFalse((destination / "DuneHunter").exists())
            edited = destination / paths[2]
            edited.write_bytes(b"local changes")
            with self.assertRaisesRegex(ValueError, "Different asset already exists"):
                copy_template_content(source, destination)
            self.assertEqual(edited.read_bytes(), b"local changes")


class AppearanceTest(unittest.TestCase):
    def test_uses_actual_mesh_and_animation_in_blueprint(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            path = root / "ThirdPerson/Blueprints/BP_ThirdPersonCharacter.uasset"
            path.parent.mkdir(parents=True)
            path.touch()
            ue = MagicMock()
            ue.Paths.convert_relative_path_to_full.return_value = str(root)
            defaults = ue.get_default_object.return_value
            component = defaults.get_component_by_class.return_value
            mesh, animation = MagicMock(), MagicMock()
            component.get_editor_property.side_effect = {
                "skeletal_mesh_asset": mesh, "anim_class": animation,
            }.__getitem__
            self.assertEqual(appearance(ue), (mesh, animation))
            ue.EditorAssetLibrary.load_blueprint_class.assert_called_once_with(
                "/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter")

    def test_missing_blueprint_reports_animation_inventory(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            path = root / "ThirdPerson/Animations/ABP_Alternative.uasset"
            path.parent.mkdir(parents=True)
            path.touch()
            ue = MagicMock()
            ue.Paths.convert_relative_path_to_full.return_value = str(root)
            with self.assertRaisesRegex(RuntimeError, "ABP_Alternative"):
                appearance(ue)


if __name__ == "__main__":
    unittest.main()
