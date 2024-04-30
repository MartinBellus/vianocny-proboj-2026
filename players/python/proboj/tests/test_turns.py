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
