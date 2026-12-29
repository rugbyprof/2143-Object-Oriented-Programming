"""The Battle Arena: weapons, fighters, parties, and battles.

Every class and every function you have to write is in this file. The
docstrings are the instructions. Run the tests to see what's left:

    python3 -m unittest
"""

from dataclasses import dataclass


# ---------------------------------------------------------------- Part 1
# TODO: make this a frozen dataclass with three fields, in this order:
#       name (str), sides (int), and bonus (int, and 0 if you leave it out)
class Weapon:
    """A weapon: its name, the die it rolls for damage, and its bonus.

    The bonus is added when you attack, and again to the damage. A weapon
    never changes once it's made.
    """

    @classmethod
    def from_text(cls, text):
        """Build a weapon from text such as "longsword d8 3".

        The words are the name, the die, and the bonus. The bonus can be left
        out: "club d4" has a bonus of 0. The name is always one word.
        """
        raise NotImplementedError("Weapon.from_text")  # TODO

    @property
    def average(self):
        """The average damage: the middle of the die, plus the bonus.

        A d8 averages 4.5, so "longsword d8 3" is 7.5.
        """
        raise NotImplementedError("Weapon.average")  # TODO


# ---------------------------------------------------------------- Part 2
class Fighter:
    """Somebody who can fight: a name, hit points, armor, and a weapon.

    hp is always a whole number from 0 to max_hp, no matter what other code
    tries to do. A new fighter starts with full hp.
    """

    attack_die = 20          # a class attribute: every fighter shares it

    def __init__(self, name, max_hp, armor, weapon):
        """Store the four values, and start with full hp.

        Raises:
            ValueError: If max_hp is less than 1.
        """
        raise NotImplementedError("Fighter.__init__")  # TODO

    @classmethod
    def from_line(cls, line):
        """Build a fighter from a line of a team file.

        Such as "Brienne, 28, 16, longsword d8 3": the name, max_hp, armor,
        and then the weapon, for Weapon.from_text.
        """
        raise NotImplementedError("Fighter.from_line")  # TODO

    @property
    def hp(self):
        """Current hit points, from 0 to max_hp."""
        raise NotImplementedError("Fighter.hp, the getter")  # TODO

    @hp.setter
    def hp(self, value):
        """Set hp. Too low turns into 0, and too high turns into max_hp.

        Raises:
            TypeError: If value isn't an int.
        """
        raise NotImplementedError("Fighter.hp, the setter")  # TODO

    @property
    def is_down(self):
        """True when hp is 0. There's no setter: it follows from hp."""
        raise NotImplementedError("Fighter.is_down")  # TODO

    def take_damage(self, amount):
        """Lose this many hit points.

        Raises:
            ValueError: If amount is negative.
        """
        raise NotImplementedError("Fighter.take_damage")  # TODO

    def heal(self, amount):
        """Gain up to this many hit points, and return how many you gained.

        A fighter who's down stays down, and gains 0.

        Raises:
            ValueError: If amount is negative.
        """
        raise NotImplementedError("Fighter.heal")  # TODO

    def attack(self, target, dice):
        """Attack target once, and return one line that says what happened.

        1. Roll one die with attack_die sides, and add the weapon's bonus.
        2. If the total is less than the target's armor, it's a miss.
           Don't roll for damage.
        3. If not, it's a hit. Roll the weapon's die, add the weapon's bonus,
           and have the target take that much damage.

        The line looks like one of these. The numbers in the parentheses are
        the target's hp, before and after:

            Brienne -> Snik: longsword 9 vs 15 MISS
            Brienne -> Snik: longsword 17 vs 15 HIT for 8 (7 -> 0)
        """
        raise NotImplementedError("Fighter.attack")  # TODO

    def __str__(self):
        """For people: "Brienne 28/28"."""
        raise NotImplementedError("Fighter.__str__")  # TODO

    def __repr__(self):
        """For programmers: "Fighter('Brienne', hp=28, max_hp=28)"."""
        raise NotImplementedError("Fighter.__repr__")  # TODO


# ---------------------------------------------------------------- Part 3
class Party:
    """A named team of fighters. No two of them can have the same name."""

    def __init__(self, name):
        """Start with a name, and an empty list that only this party uses."""
        raise NotImplementedError("Party.__init__")  # TODO

    @classmethod
    def from_lines(cls, name, lines):
        """Build a party from its name and a list of lines, one per fighter."""
        raise NotImplementedError("Party.from_lines")  # TODO

    def add(self, fighter):
        """Add a fighter to the end of the party.

        Raises:
            ValueError: If somebody in the party already has that name.
        """
        raise NotImplementedError("Party.add")  # TODO

    @property
    def members(self):
        """Everybody, as a tuple, so that nobody can change the real list."""
        raise NotImplementedError("Party.members")  # TODO

    def standing(self):
        """Return a list of the members who aren't down, in order."""
        raise NotImplementedError("Party.standing")  # TODO

    @property
    def is_defeated(self):
        """True when nobody is standing. An empty party is defeated, too."""
        raise NotImplementedError("Party.is_defeated")  # TODO

    def __len__(self):
        """The number of members, standing or not."""
        raise NotImplementedError("Party.__len__")  # TODO

    def __str__(self):
        """For people: "The Bonepile: Snik 0/7, Grak 31/59"."""
        raise NotImplementedError("Party.__str__")  # TODO


# ---------------------------------------------------------------- Part 4
class Battle:
    """Two parties, some dice, and the rules for whose turn it is."""

    def __init__(self, party_a, party_b, dice):
        """Store what you're given. Battle doesn't make its own dice."""
        raise NotImplementedError("Battle.__init__")  # TODO

    @staticmethod
    def pick_target(fighters):
        """Return the fighter with the lowest hp. In a tie, the first one."""
        raise NotImplementedError("Battle.pick_target")  # TODO

    def take_turns(self, attackers, defenders):
        """Give everybody who's standing in attackers one turn, in order.

        On a turn, a fighter attacks the target that pick_target chooses from
        the defenders who are still standing. If that knocks the target down,
        add another line: "Snik is down!" Stop as soon as the defenders are
        defeated. Return the list of lines.
        """
        raise NotImplementedError("Battle.take_turns")  # TODO

    def run(self, max_rounds=20):
        """Run the whole battle, and return its lines in a list. Don't print.

        1. Start with "=== The Lantern Company vs The Bonepile ===".
        2. For each round, add "--- Round 1 ---" (then 2, and so on). Party A
           takes its turns, and then party B takes its turns.
        3. Stop when a party is defeated, even in the middle of a round, or
           after max_rounds.
        4. Add one line for each party, with str(party).
        5. End with "The Lantern Company wins!", or with "It's a draw." if
           both parties are still standing.
        """
        raise NotImplementedError("Battle.run")  # TODO
