"""Dice for the Battle Arena. PROVIDED: read it, but don't change it."""

import random


class Dice:
    """Real dice. The same seed gives the same rolls on every computer."""

    def __init__(self, seed):
        self._random = random.Random(seed)

    def roll(self, sides):
        """Return a whole number from 1 to sides."""
        return int(self._random.random() * sides) + 1


class ScriptedDice:
    """Fake dice for tests. They roll the numbers you give them, in order.

    ScriptedDice isn't derived from Dice. It doesn't have to be. Your code
    only calls roll(sides), so anything with a roll method works.
    """

    def __init__(self, *rolls):
        self._rolls = list(rolls)

    def roll(self, sides):
        """Return the next number in the script."""
        if not self._rolls:
            raise AssertionError(f"nobody expected a d{sides} roll here")
        value = self._rolls.pop(0)
        if not 1 <= value <= sides:
            raise AssertionError(f"a d{sides} can't roll {value}")
        return value

    def __len__(self):
        """Return how many rolls are left."""
        return len(self._rolls)
