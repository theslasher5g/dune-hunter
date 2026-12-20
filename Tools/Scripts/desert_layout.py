"""Deterministic placement plan in centimetres. +X runs from the start to the bar."""

from dataclasses import dataclass
import math
import random

START = (-2350, 0, 110)
HOUSES = [(x, y) for x in (-2200, 0, 2200) for y in (-1850, 1850)]
CANTINA = (4400, 0)
BOARD = (5250, 180, 155)
BOARD_APPROACH = (5020, 180, 100)
SEATS = [(4150, -805, 90), (4150, 805, -90), (4610, -550, 0)]
LAMPS = [(4020, -500, 365), (4050, 590, 365), (4890, -550, 345), (4920, 825, 375)]
WALKS = [
    [(-2800, -780), (-720, -780), (-720, -275), (-2800, -275)],
    [(850, 740), (-1400, 740), (-1400, 245), (850, 245)],
    [(2600, -730), (2600, -245), (220, -245), (220, -730)],
    [(2900, 270), (2900, 750), (1220, 750), (1220, 270)],
    [(3650, 0), (3150, 0), (3150, -1450), (3650, -1450), (3150, -1450), (3150, 0)],
]
PATROLS = [
    [(-3200, -950), (2950, -950), (2950, 950), (-3200, 950)],
    [(2850, 930), (-3000, 930), (-3000, -930), (2850, -930)],
    [(-1100, -2700), (-1100, -1000), (1100, -1000), (1100, -2700)],
    [(1120, 2650), (1120, 1020), (-1120, 1020), (-1120, 2650)],
    [(3100, 1650), (3100, -1650), (5700, -1650), (5700, 1650)],
]


@dataclass(frozen=True)
class Part:
    label: str
    center: tuple
    size: tuple
    finish: str
    shape: str = "Cube"
    yaw: float = 0
    collision: bool = True


def layout():
    parts = []
    add = lambda *args: parts.append(Part(*args))
    add("Sand", (0, 0, -50), (24000, 20000, 100), "Sand")
    rng = random.Random(37)
    for index in range(32):
        a = index * math.tau / 32
        x, y = math.cos(a), math.sin(a)
        add("Dune", (9600*x, 7900*y, -140), (4350, 3400, rng.randrange(1250, 2350)),
            "Dune", "Sphere", math.degrees(a), False)
        add("Rock", (7700*x, 5600*y, 15), (rng.randrange(200, 880), 550, rng.randrange(450, 1500)),
            "Stone", "Sphere", index * 37)

    # Six hollow houses. The bottom of each dome stays above the lintel.
    for i, (x, y) in enumerate(HOUSES):
        front = 1 if y < 0 else -1
        name = f"House{i+1}"
        finish = "Clay" if i % 3 else "Chalk"
        for side in (-1, 1):
            add(name, (x+side*485, y, 175), (30, 960, 350), finish)
            add(name, (x+side*300, y+front*475, 175), (400, 30, 350), finish)
            add(name+" frame", (x+side*115, y+front*503, 128), (30, 35, 256), "Rust")
        add(name, (x, y-front*475, 175), (1000, 30, 350), finish)
        add(name+" lintel", (x, y+front*475, 305), (200, 30, 90), finish)
        add(name+" roof", (x, y, 355), (1020, 1010, 24), finish)
        add(name+" dome", (x, y, 450), (960, 940, 400), finish, "Sphere", 0, False)
        add(name+" vent", (x+340, y-255*front, 436), (78, 78, 230), "Rust", "Cylinder")
        add(name+" bench", (x, y-front*370, 24), (510, 110, 48), "Stone")

    # Cantina shell with an open west entrance and two recessed booths.
    for side in (-1, 1):
        add("Outer wall", (4400, side*1240, 240), (1900, 40, 480), "Clay")
        add("Entrance", (3460, side*700, 240), (40, 1080, 480), "Chalk")
        for x in (3790, 4500):
            add("Booth divider", (x, side*945, 115), (40, 535, 230), "Clay")
        add("Bench", (4150, side*805, 22), (405, 100, 44), "Indigo")
        add("Backrest", (4150, side*863, 70), (405, 20, 124), "Indigo")
        add("Table stem", (4150, side*585, 40), (58, 58, 80), "Metal", "Cylinder")
        add("Table", (4150, side*585, 86), (232, 232, 12), "Rust", "Cylinder")
    add("Entrance lintel", (3460, 0, 397), (40, 320, 166), "Chalk")
    add("East wall", (5330, 0, 240), (40, 2480, 480), "Clay")
    add("Cantina roof", (4400, 0, 485), (1960, 2560, 30), "Chalk")
    add("Door canopy", (3310, 0, 322), (320, 710, 25), "Indigo")
    add("Counter", (4810, -550, 53), (132, 960, 106), "Stone")
    add("Counter top", (4810, -550, 112), (174, 995, 12), "Rust")
    add("Stool", (4610, -550, 22), (90, 90, 44), "Indigo", "Cylinder")
    add("Bandstand", (4910, 810, 24), (665, 705, 48), "Rust")
    add("Step", (4530, 810, 12), (100, 480, 24), "Stone")
    for x, y, z in LAMPS:
        add("Lamp shade", (x, y, z+47), (100, 100, 25), "Metal", "Cylinder")
    for x, y in [(-3610, 1450), (-3710, -1600), (3600, 2020), (5600, -2400)]:
        for height, width, depth in [(90, 210, 180), (520, 68, 860), (845, 162, 45), (970, 112, 195)]:
            add("Condenser", (x, y, height), (width, width, depth), "Metal", "Cylinder")
    for x, y in [(-3180, 1670), (-3050, 1670), (-3180, -1860), (345, 1190), (3970, 2220)]:
        add("Cargo", (x, y, 58), (115, 115, 116), "Rust")
    add("Speeder hull", (-2240, 3000, 85), (680, 235, 95), "Indigo")
    add("Speeder cockpit", (-2300, 3000, 150), (245, 168, 118), "Metal", "Sphere")
    for side in (-1, 1):
        add("Speeder nacelle", (-2400, 3000+side*141, 85), (420, 78, 93), "Rust")
    return parts
