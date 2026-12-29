"""Worksheet 12: Small Python Classes.

Finish the classes in this file. The docstrings say what each one does, and
the tests tell you when it's right:

    python3 -m unittest              # every test
    python3 -m unittest -k Q2        # only the tests for Question 2
"""

from dataclasses import dataclass


# ------------------------------------------------------------ Question 2
# This class has four bugs. Fix them. Don't change what it's supposed to do.
class Basket:
    """Somebody's fruit. Every basket has its own list."""

    fruit = []

    def __init__(self, owner):
        owner = owner

    def add(name):
        self.fruit.append(name)

    def __len__(self):
        return len(self.fruit)

    def __str__(self):
        """Such as "Ana: apple, pear"."""
        print(f"{self.owner}: {', '.join(self.fruit)}")


# ------------------------------------------------------------ Question 3
class Tire:
    """A bike tire. Its psi (the pressure) is always from 0 to max_psi."""

    max_psi = 90             # every tire shares this

    def __init__(self, psi=60):
        """Start with this much pressure. A bad value raises a ValueError."""
        raise NotImplementedError("Tire.__init__")  # TODO

    @property
    def psi(self):
        """The pressure."""
        raise NotImplementedError("Tire.psi")  # TODO

    @psi.setter
    def psi(self, value):
        """Set the pressure.

        Raises a ValueError, and changes nothing, if value is below 0 or
        above max_psi.
        """
        raise NotImplementedError("Tire.psi")  # TODO

    @property
    def is_flat(self):
        """True when the pressure is under 20. It has no setter."""
        raise NotImplementedError("Tire.is_flat")  # TODO

    def pump(self, strokes):
        """Add 2 psi for each stroke, and return the new pressure."""
        raise NotImplementedError("Tire.pump")  # TODO

    def __str__(self):
        """Such as "60 psi", or "12 psi (flat)"."""
        raise NotImplementedError("Tire.__str__")  # TODO


# ------------------------------------------------------------ Question 4
# TODO: make this a frozen dataclass with three fields, in this order:
#       flavor (str), cents (int), and count (int, and 1 if you leave it out)
class Muffin:
    """One line of an order: some muffins of the same flavor."""

    @classmethod
    def from_text(cls, text):
        """Build one from text such as "lemon, 250, 3" or "lemon, 250".

        The parts are the flavor, the price of one in cents, and the count.
        The flavor can have spaces inside of it, but none at the ends.
        """
        raise NotImplementedError("Muffin.from_text")  # TODO

    @property
    def total(self):
        """What the whole line costs, in cents."""
        raise NotImplementedError("Muffin.total")  # TODO


# ------------------------------------------------------------ Question 5
class MuffinBox:
    """A box of muffins, with a label."""

    def __init__(self, label):
        """Start with a label, and an empty list that only this box uses."""
        raise NotImplementedError("MuffinBox.__init__")  # TODO

    def add(self, muffin):
        """Put a Muffin in the box."""
        raise NotImplementedError("MuffinBox.add")  # TODO

    def __len__(self):
        """How many muffins there are. "lemon, 250, 3" counts as 3."""
        raise NotImplementedError("MuffinBox.__len__")  # TODO

    @property
    def total(self):
        """What the whole box costs, in cents."""
        raise NotImplementedError("MuffinBox.total")  # TODO

    def cheapest(self):
        """Return the Muffin with the lowest price for one.

        In a tie, it's the one that was added first. Raises a ValueError if
        the box is empty.
        """
        raise NotImplementedError("MuffinBox.cheapest")  # TODO
