"""Run from the Unreal Python console during a fresh, unpaused single-player PIE session."""

from collections import Counter
import math
import time
import unreal as ue

GAME = ue.GameplayStatics


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def positions(world):
    result = {}
    for pawn in GAME.get_all_actors_of_class(world, ue.DHCivilian):
        owner = pawn.get_owner()
        require(isinstance(owner, ue.DHSettlementPoint), "Civilian without a spawn point")
        key = owner.get_name()
        require(key not in result, "Duplicate civilian on " + key)
        location = pawn.get_actor_location()
        result[key] = (str(owner.get_editor_property("purpose")), (location.x, location.y, location.z))
    return result


def check_settlement(world):
    guards = GAME.get_all_actors_of_class(world, ue.DHTrooper)
    require(len(guards) == 5, "Expected five patrols")
    for guard in guards:
        require(isinstance(guard.get_controller(), ue.DHTrooperController), "No patrol controller")
    boards = GAME.get_all_actors_of_class(world, ue.DHBountyBoard)
    require(len(boards) == 1, "Expected a single cantina board")
    player = GAME.get_player_pawn(world, 0)
    interaction = player.get_component_by_class(ue.InteractionComponent)
    bounty = player.get_component_by_class(ue.BountyComponent)
    interaction.interact()
    require(not bounty.is_open(), "Board opened from the player start")
    board = boards[0].get_actor_location()
    player.set_actor_location(ue.Vector(board.x - 230, board.y, 100), False, True)
    player.get_controller().set_control_rotation(ue.Rotator(yaw=0))
    yield 0.25
    interaction.interact()
    require(bounty.is_open() and bounty.get_entry_count() == 3, "Expected three bounty rows")
    interaction.interact()
    require(not bounty.is_open(), "Board did not close")
    interaction.interact()
    player.set_actor_location(ue.Vector(board.x - 810, board.y, 100), False, True)
    yield 0.25
    require(not bounty.is_open(), "Board remained open after moving away")
    starts = [guard.get_actor_location() for guard in guards]
    before = positions(world)
    require(Counter(role for role, _ in before.values()) == {"Seat": 3, "Walk": 5},
            "Expected three guests and five pedestrians")
    yield 4.0
    after = positions(world)
    require(any(math.hypot(g.get_actor_location().x - p.x, g.get_actor_location().y - p.y) > 75
                for g, p in zip(guards, starts)), "Patrols are not moving")
    GAME.apply_damage(guards[0], 1000.0, player.get_controller(), player, ue.DamageType)
    yield 0.25
    require(len(GAME.get_all_actors_of_class(world, ue.DHTrooper)) == 4, "Guard survived lethal damage")
    require(before.keys() == after.keys(), "Population changed")
    for key, (role, start) in before.items():
        distance = math.dist(start, after[key][1])
        require(distance < 5 if role == "Seat" else distance > 75,
                f"{key} ({role}) moved {distance:.0f} cm")


def check_combat(world):
    player = GAME.get_player_pawn(world, 0)
    targets = GAME.get_all_actors_of_class(world, ue.DHPracticeTarget)
    require(len(targets) == 1, "Start a fresh L_PlayerTest session")
    target = targets[0]
    for expected in (65, 30, 0):
        origin = player.get_actor_location()
        require(player.get_component_by_class(ue.WeaponComponent).fire(origin, target.get_actor_location() - origin),
                "Blaster rejected shot")
        health = player.get_component_by_class(ue.HealthComponent)
        require(health.get_health() == expected, f"Expected {expected} HP, got {health.get_health()}")
        yield 0.4
    yield 2.0
    replacement = GAME.get_player_pawn(world, 0)
    require(replacement and replacement != player, "No replacement pawn")
    health = replacement.get_component_by_class(ue.HealthComponent)
    require(health.get_health() == health.get_max_health(), "Respawn without full health")
    origin = replacement.get_actor_location()
    replacement.get_component_by_class(ue.WeaponComponent).fire(origin, target.get_actor_location() - origin)
    yield 0.4
    require(not GAME.get_all_actors_of_class(world, ue.DHPracticeTarget), "Target still alive")


def verify():
    editor = ue.get_editor_subsystem(ue.UnrealEditorSubsystem)
    world = editor.get_game_world()
    require(world and GAME.get_player_pawn(world, 0), "Start Play in Editor first")
    test = check_settlement(world) if positions(world) else check_combat(world)
    due = GAME.get_time_seconds(world)
    deadline = time.monotonic() + 30

    def tick(_delta):
        nonlocal due
        try:
            require(editor.get_game_world() == world and time.monotonic() < deadline, "Test ended or timed out")
            now = GAME.get_time_seconds(world)
            if now < due:
                return
            due = now + next(test)
        except StopIteration:
            ue.unregister_slate_post_tick_callback(handle)
            ue.log("Dune Hunter PIE test passed")
        except Exception:
            ue.unregister_slate_post_tick_callback(handle)
            raise

    handle = ue.register_slate_post_tick_callback(tick)


verify()
