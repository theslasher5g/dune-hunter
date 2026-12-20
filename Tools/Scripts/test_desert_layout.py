"""Run with python -m unittest discover -s Tools/Scripts (no UE installation needed)."""

import math
import unittest
import desert_layout as plan


class ClearanceTest(unittest.TestCase):
    def setUp(self):
        # Conservatively enclose round props in boxes. Ignore floor and overhead geometry.
        self.obstacles = [p for p in plan.layout() if p.collision and
                          p.center[2] + p.size[2]/2 > 0 and p.center[2] - p.size[2]/2 < 192]

    def check_segment(self, start, end, radius):
        # Axis-aligned segments swept against expanded obstacle bounds.
        for part in self.obstacles:
            if part.label == "Rock":
                extent = [math.hypot(*part.size[:2])/2] * 2
            else:
                self.assertEqual(part.yaw, 0)
                extent = [s/2 for s in part.size[:2]]
            entry, leave = 0.0, 1.0
            for i in (0, 1):
                limit = extent[i] + radius
                delta = end[i] - start[i]
                offset = part.center[i] - start[i]
                if delta:
                    a, b = sorted(((offset-limit)/delta, (offset+limit)/delta))
                    entry, leave = max(entry, a), min(leave, b)
                elif abs(offset) > limit:
                    break
            else:
                self.assertGreater(entry, leave, f"{start} to {end} intersects {part}")

    def test_doors_and_cantina(self):
        self.check_segment(plan.START, (4700, 0), 42)
        self.check_segment((4400, 0), (4400, plan.BOARD_APPROACH[1]), 42)
        self.check_segment((4400, plan.BOARD_APPROACH[1]), plan.BOARD_APPROACH, 42)
        self.check_segment(plan.BOARD_APPROACH, plan.BOARD, 0)
        self.assertLess(math.dist(plan.BOARD_APPROACH, plan.BOARD), 350)
        for x, y in plan.HOUSES:
            self.check_segment((x, 0), (x, y), 42)
        for x in (3750, 4350):
            self.check_segment((x, 0), (x, 410), 42)

    def test_routes(self):
        for route in plan.WALKS + plan.PATROLS:
            for start, end in zip(route, route[1:] + route[:1]):
                self.assertGreater(math.dist(start, end), 100)
                self.check_segment(start, end, 48)

    def test_seats(self):
        self.assertTrue(6 <= len(plan.SEATS) + len(plan.WALKS) <= 10)
        for x, y, _ in plan.SEATS:
            seats = [p for p in self.obstacles if p.label in ("Bench", "Stool") and
                     p.center[:2] == (x, y) and p.center[2] + p.size[2]/2 == 44]
            self.assertEqual(len(seats), 1)
