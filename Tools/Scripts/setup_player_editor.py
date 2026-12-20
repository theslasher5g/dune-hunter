"""Run only in the isolated editor process launched by Tools/setup_player.py."""

import os
import sys
from pathlib import Path

import unreal

PLAYER = "/Game/DuneHunter/Characters/BP_DHPlayer"
MODE = "/Game/DuneHunter/Characters/BP_DHGameMode"
LEVEL = "/Game/DuneHunter/Maps/L_PlayerTest"
ASSETS = unreal.EditorAssetLibrary
BLUEPRINTS = unreal.BlueprintEditorLibrary


def template_asset(*names):
    folder = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()))
    for name in names:
        matches = list((folder / "Characters").rglob(name + ".uasset"))
        if len(matches) == 1:
            return "/Game/" + matches[0].relative_to(folder).with_suffix("").as_posix()
    raise RuntimeError(f"Missing or ambiguous template assets: {names}")


def blueprint(path, parent, defaults):
    if ASSETS.does_asset_exist(path):
        result = ASSETS.load_blueprint_class(path)
        if not result or not isinstance(unreal.get_default_object(result), parent):
            raise RuntimeError(f"Unexpected Blueprint parent at {path}")
        return result

    asset = BLUEPRINTS.create_blueprint_asset_with_parent(path, parent)
    if not asset or not BLUEPRINTS.compile_blueprint(asset):
        raise RuntimeError(f"Cannot compile {path}")
    generated = BLUEPRINTS.generated_class(asset)
    cdo = unreal.get_default_object(generated)
    for key, value in defaults.items():
        cdo.set_editor_property(key, value)
    if not ASSETS.save_loaded_asset(asset, False):
        raise RuntimeError(f"Cannot save {path}")
    return generated


def prepare_level():
    levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    content = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()))
    existing = (content / (LEVEL.removeprefix("/Game/") + ".umap")).is_file()
    if existing:
        if not levels.load_level(LEVEL):
            raise RuntimeError(f"Cannot load {LEVEL}")
    elif not levels.new_level(LEVEL, is_partitioned_world=True):
        raise RuntimeError(f"Cannot create {LEVEL}")

    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    if not world.get_world_settings().get_editor_property("world_partition"):
        raise RuntimeError("The player test level must use World Partition.")

    if not existing:
        # Dimensions in cm. The engine cube has sides of one metre.
        cube = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")

        def block(label, position, size):
            actor = actors.spawn_actor_from_object(cube, unreal.Vector(*position))
            actor.set_actor_label(label)
            actor.set_actor_scale3d(unreal.Vector(*(side / 100 for side in size)))
            actor.set_editor_property("is_spatially_loaded", False)

        block("Movement floor", (0, 0, -25), (5000, 3600, 50))
        block("Camera wall", (1200, 0, 175), (50, 1200, 350))
        block("Crouch clearance", (0, 0, 145), (400, 500, 30))
        block("Jump obstacle", (-450, 750, 30), (100, 500, 60))
        start = actors.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-950, 0, 110))
        start.set_editor_property("is_spatially_loaded", False)
        sun = actors.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(0, 0, 600),
                                            unreal.Rotator(pitch=-55, yaw=-30))
        sun.light_component.set_mobility(unreal.ComponentMobility.MOVABLE)
        sun.light_component.set_intensity(8.0)
        actors.spawn_actor_from_class(unreal.SkyAtmosphere, unreal.Vector(0, 0, 0))
        if not unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True):
            raise RuntimeError("Failed to save level and external actors.")

    placed = actors.get_all_level_actors()
    if not any(isinstance(actor, unreal.DHPracticeTarget) for actor in placed):
        target = actors.spawn_actor_from_class(unreal.DHPracticeTarget, unreal.Vector(-320, -630, 105))
        target.set_editor_property("is_spatially_loaded", False)
        if not unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True):
            raise RuntimeError("Cannot save practice target.")
    if not any(isinstance(actor, unreal.PlayerStart) for actor in placed):
        raise RuntimeError("Missing PlayerStart. Check the existing level before retrying.")
    if not any(isinstance(actor, unreal.StaticMeshActor) for actor in placed):
        raise RuntimeError("Missing test geometry.")


def setup():
    if "DH_SETUP_MARKER" not in os.environ:
        raise RuntimeError("Launch with Tools/setup_player.py in a separate editor process.")
    marker = Path(os.environ["DH_SETUP_MARKER"])
    unreal.AssetRegistryHelpers.get_asset_registry().search_all_assets(True)
    mesh = ASSETS.load_asset(template_asset("SKM_Quinn_Simple", "SKM_Quinn"))
    animation = ASSETS.load_blueprint_class(template_asset("ABP_Quinn", "ABP_Manny"))
    if not mesh or not animation:
        raise RuntimeError("Could not load the Third Person mannequin or animation.")
    player = blueprint(PLAYER, unreal.DHPlayerCharacter, {"body_mesh": mesh, "body_animation": animation})
    player_defaults = unreal.get_default_object(player)
    if not all(player_defaults.get_editor_property(prop) for prop in ("body_mesh", "body_animation")):
        raise RuntimeError("Check Body Mesh and Body Animation in BP_DHPlayer.")
    mode = blueprint(MODE, unreal.GameModeBase, {"default_pawn_class": player})
    defaults = unreal.get_default_object(mode)
    if defaults.get_editor_property("hud_class") in (None, unreal.HUD.static_class()):
        defaults.set_editor_property("hud_class", unreal.DHCombatHUD.static_class())
        if not ASSETS.save_asset(MODE, False):
            raise RuntimeError("Cannot save HUD class.")
    if unreal.get_default_object(mode).get_editor_property("default_pawn_class") != player:
        raise RuntimeError("Check Default Pawn Class in BP_DHGameMode.")
    prepare_level()
    sys.path.insert(0, ue_scripts_path())
    import setup_desert
    civilian = blueprint("/Game/DuneHunter/Characters/BP_DHCivilian", unreal.DHCivilian, {})
    controller = blueprint("/Game/DuneHunter/AI/BP_DHTrooperController", unreal.DHTrooperController, {})
    guard = blueprint("/Game/DuneHunter/Characters/BP_DHTrooper", unreal.DHTrooper,
                      {"ai_controller_class": controller})
    setup_desert.generate(civilian, guard)
    marker.parent.mkdir(parents=True, exist_ok=True)
    marker.write_text(setup_desert.LEVEL, encoding="utf-8")


def ue_scripts_path():
    project = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
    return str(Path(project) / "Tools/Scripts")


setup()
