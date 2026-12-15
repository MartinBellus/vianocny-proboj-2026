import unittest

from proboj.turns import MoveTurn, ShootTurn, PingTurn, Turn
from proboj.types import Point


class TestTurnMarshal(unittest.TestCase):
    def test_turn_items(self):
        cases = [
            (MoveTurn(Point(1, 2)), "MOVE 1 2"),
            (ShootTurn(Point(1, 2)), "SHOOT 1 2"),
            (PingTurn(Point(1, 2), 3), "PING 1 2 3"),
        ]

        for inp, out in cases:
            self.assertEqual(inp.marshal(), out)

    def test_turn(self):
        turn = Turn(MoveTurn(Point(1, 2)), ShootTurn(Point(1, 2)), PingTurn(Point(1, 2), 3))
        self.assertEqual(turn.marshal(), "MOVE 1 2\nSHOOT 1 2\nPING 1 2 3")

        with self.assertRaises(ValueError):
            turn = Turn(MoveTurn(Point(1, 2)), ShootTurn(Point(1, 2)), PingTurn(Point(1, 2), 3), 45)

    def test_turn_builder(self):
        turn = Turn()
        turn.shoot(Point(3, 4)).move(Point(1, 2)).ping(Point(5, 6), 2)
        self.assertEqual(turn.marshal(), "MOVE 1 2\nSHOOT 3 4\nPING 5 6 2")

        turn.move(Point(7, 8))
        self.assertEqual(turn.marshal(), "MOVE 7 8\nSHOOT 3 4\nPING 5 6 2")
