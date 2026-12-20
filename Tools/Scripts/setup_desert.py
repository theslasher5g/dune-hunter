"""Build a World Partition settlement in the isolated setup commandlet."""

import os
from pathlib import Path
import unreal as ue
import desert_layout as plan
from desert_assets import create_materials, names, bounties

LEVEL = "/Game/DuneHunter/Maps/L_TatooTestmap"
TAG = "DH_GeneratedDesert"
ACTORS = ue.get_editor_subsystem(ue.EditorActorSubsystem)


def mark(actor, label):
    actor.set_actor_label(label)
    actor.set_editor_property("tags", [TAG])
    # Keep this small vertical slice loaded, including in headless editor runs.
    actor.set_editor_property("is_spatially_loaded", False)
    return actor


def place(kind, label, location, yaw=0, pitch=0):
    rotation = ue.Rotator(yaw=yaw, pitch=pitch)
    actor = ACTORS.spawn_actor_from_class(kind, ue.Vector(*location), rotation)
    if not actor:
        raise RuntimeError(f"Spawn failed for {label}")
    return mark(actor, label)


def lighting():
    place(ue.SkyAtmosphere, "Atmosphere", (0, 0, 0))
    sky = place(ue.SkyLight, "Fill", (0, 0, 700))
    sky_component = sky.get_component_by_class(ue.SkyLightComponent)
    sky_component.set_mobility(ue.ComponentMobility.MOVABLE)
    sky_component.set_editor_property("real_time_capture", True)
    for i, (yaw, pitch, lux, color) in enumerate([
        (-32, -47, 16, (1, 0.82, 0.61)), (115, -24, 3, (0.66, 0.79, 1))
    ]):
        sun = place(ue.DirectionalLight, f"Sun {i+1}", (0, 0, 800+i*200), yaw, pitch)
        light = sun.light_component
        light.set_mobility(ue.ComponentMobility.MOVABLE)
        light.set_editor_property("atmosphere_sun_light", True)
        light.set_editor_property("atmosphere_sun_light_index", i)
        light.set_editor_property("forward_shading_priority", 1-i)
        light.set_cast_shadows(i == 0)
        light.set_light_color(ue.LinearColor(*color, 1))
        light.set_intensity(lux)
    for i, position in enumerate(plan.LAMPS):
        light = place(ue.PointLight, f"Booth light {i+1}", position).light_component
        light.set_mobility(ue.ComponentMobility.MOVABLE)
        light.set_intensity(2600)
        light.set_light_color(ue.LinearColor(1, 0.52, 0.24, 1))
        light.set_attenuation_radius(790)


def route(role, index, points, yaw=0):
    x, y = points[0]
    actor = place(ue.DHSettlementPoint, f"{role} {index+1}", (x, y, 0), yaw)
    actor.set_editor_property("purpose", role)
    path = actor.get_component_by_class(ue.SplineComponent)
    path.set_spline_points([ue.Vector(px, py, 0) for px, py in points], ue.SplineCoordinateSpace.WORLD)
    for i in range(len(points)):
        path.set_spline_point_type(i, ue.SplinePointType.LINEAR)
    path.set_closed_loop(len(points) > 1)


def tagged():
    return [a for a in ACTORS.get_all_level_actors() if TAG in map(str, a.get_editor_property("tags"))]


def ensure_board():
    # Separate from the geometry tag so older levels upgrade without a rebuild.
    boards = [a for a in ACTORS.get_all_level_actors() if isinstance(a, ue.DHBountyBoard)]
    if len(boards) > 1:
        raise RuntimeError("Multiple bounty boards in the settlement. Check the existing actors.")
    if boards:
        board = boards[0]
    else:
        board = ACTORS.spawn_actor_from_class(ue.DHBountyBoard, ue.Vector(*plan.BOARD), ue.Rotator(yaw=180))
        board.set_actor_label("Bounty Board")
        board.set_editor_property("is_spatially_loaded", False)
    for key, factory in [("names", names), ("bounties", bounties)]:
        if not board.get_editor_property(key):
            board.set_editor_property(key, factory())


def assign_population(actors, civilian, guard):
    counts = {"Walk": 0, "Seat": 0, "Patrol": 0}
    for actor in actors:
        if not isinstance(actor, ue.DHSettlementPoint):
            continue
        role = str(actor.get_editor_property("purpose"))
        counts[role] += 1
        spline = actor.get_component_by_class(ue.SplineComponent)
        if spline.get_number_of_spline_points() < (1 if role == "Seat" else 2):
            raise RuntimeError(f"Invalid spline on {actor.get_actor_label()}")
        if role != "Patrol" and actor.get_editor_property("civilian_class") in (None, ue.DHCivilian.static_class()):
            actor.set_editor_property("civilian_class", civilian)
        if role == "Patrol" and actor.get_editor_property("trooper_class") in (None, ue.DHTrooper.static_class()):
            actor.set_editor_property("trooper_class", guard)
    if counts != {"Walk": len(plan.WALKS), "Seat": len(plan.SEATS), "Patrol": len(plan.PATROLS)}:
        raise RuntimeError(f"Unexpected spawn counts {counts}")
    ensure_board()
    if not ue.EditorLoadingAndSavingUtils.save_dirty_packages(True, True):
        raise RuntimeError("Could not save settlement and external actors")


def generate(civilian, guard):
    materials = create_materials()
    levels = ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    folder = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_content_dir()))
    existing = (folder / (LEVEL.removeprefix("/Game/") + ".umap")).exists()
    if existing:
        if not levels.load_level(LEVEL):
            raise RuntimeError("Cannot load settlement")
    elif not levels.new_level(LEVEL, is_partitioned_world=True):
        raise RuntimeError("Cannot create settlement")
    world = ue.get_editor_subsystem(ue.UnrealEditorSubsystem).get_editor_world()
    if not world.get_world_settings().get_editor_property("world_partition"):
        raise RuntimeError("Settlement requires World Partition")

    parts = plan.layout()
    expected = len(parts) + len(plan.WALKS) + len(plan.SEATS) + len(plan.PATROLS) + len(plan.LAMPS) + 5
    old = tagged()
    if existing and os.environ.get("DH_REBUILD_DESERT") != "1":
        if len(old) != expected:
            raise RuntimeError("Incomplete or changed map. Review it before using --rebuild-desert.")
        assign_population(old, civilian, guard)
        return
    if old and not ACTORS.destroy_actors(old):
        raise RuntimeError("Could not replace generated actors")

    shapes = {key: ue.load_asset(f"/Engine/BasicShapes/{key}.{key}") for key in ("Cube", "Sphere", "Cylinder")}
    for i, part in enumerate(parts):
        location = ue.Vector(*part.center)
        actor = ACTORS.spawn_actor_from_object(shapes[part.shape], location, ue.Rotator(yaw=part.yaw))
        mark(actor, f"{part.label} {i:03}")
        actor.set_actor_location(location, False, True)
        actor.set_actor_scale3d(ue.Vector(*(side/100 for side in part.size)))
        actor.set_actor_enable_collision(part.collision)
        actor.get_component_by_class(ue.StaticMeshComponent).set_material(0, materials[part.finish])
    place(ue.PlayerStart, "Player", plan.START)
    lighting()
    for role, paths in [("Walk", plan.WALKS), ("Patrol", plan.PATROLS)]:
        for i, points in enumerate(paths):
            route(role, i, points)
    for i, (x, y, yaw) in enumerate(plan.SEATS):
        route("Seat", i, [(x, y)], yaw)

    if len(tagged()) != expected:
        raise RuntimeError("Unexpected generated actor count")
    assign_population(tagged(), civilian, guard)
