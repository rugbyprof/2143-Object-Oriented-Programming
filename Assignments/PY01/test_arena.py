"""Tests for the Battle Arena.

    python3 -m unittest              run all of them
    python3 -m unittest -f           stop at the first one that fails
    python3 -m unittest -k Weapon    only the tests with Weapon in the name

The tests at the top are PROVIDED. Don't change them. Yours go in the class
at the bottom.
"""

import dataclasses
import unittest
from pathlib import Path

from arena import Battle, Fighter, Party, Weapon
from dice import Dice, ScriptedDice
from main import load_party

HERE = Path(__file__).parent


def make(name="Ana", hp=20, armor=12, weapon="sword d8 3"):
    """Return a fighter to test with. Change only what your test needs."""
    return Fighter(name, hp, armor, Weapon.from_text(weapon))


def party(name, *fighters):
    """Return a party with these fighters in it."""
    result = Party(name)
    for fighter in fighters:
        result.add(fighter)
    return result


class TestPart1Weapon(unittest.TestCase):
    def test_fields_and_default_bonus(self):
        club = Weapon("club", 4)
        self.assertEqual((club.name, club.sides, club.bonus), ("club", 4, 0))

    def test_equal_and_repr_come_from_dataclass(self):
        self.assertEqual(Weapon("club", 4), Weapon("club", 4, 0))
        self.assertEqual(repr(Weapon("club", 4)), "Weapon(name='club', sides=4, bonus=0)")

    def test_frozen(self):
        with self.assertRaises(dataclasses.FrozenInstanceError):
            Weapon("club", 4).bonus = 100

    def test_from_text(self):
        self.assertEqual(Weapon.from_text("longsword d8 3"), Weapon("longsword", 8, 3))
        self.assertEqual(Weapon.from_text("greatclub d12 -1"), Weapon("greatclub", 12, -1))
        self.assertEqual(Weapon.from_text("club d4"), Weapon("club", 4, 0))

    def test_from_text_uses_cls(self):
        class MagicWeapon(Weapon):
            pass
        self.assertIs(type(MagicWeapon.from_text("wand d6 1")), MagicWeapon)

    def test_average_is_a_property(self):
        self.assertEqual(Weapon("longsword", 8, 3).average, 7.5)


class TestPart2Fighter(unittest.TestCase):
    def test_starts_with_full_hp(self):
        ana = make(hp=20)
        self.assertEqual((ana.name, ana.hp, ana.max_hp, ana.armor), ("Ana", 20, 20, 12))
        self.assertEqual(ana.weapon, Weapon("sword", 8, 3))

    def test_max_hp_has_to_be_positive(self):
        with self.assertRaises(ValueError):
            make(hp=0)

    def test_hp_stays_in_range(self):
        ana = make(hp=20)
        ana.hp = -900
        self.assertEqual(ana.hp, 0)
        ana.hp = 900
        self.assertEqual(ana.hp, 20)

    def test_hp_has_to_be_an_int(self):
        ana = make(hp=20)
        with self.assertRaises(TypeError):
            ana.hp = "banana"
        with self.assertRaises(TypeError):
            ana.hp = 12.5
        self.assertEqual(ana.hp, 20)

    def test_is_down_follows_hp(self):
        ana = make()
        self.assertIs(ana.is_down, False)
        ana.hp = 0
        self.assertIs(ana.is_down, True)
        with self.assertRaises(AttributeError):
            ana.is_down = False

    def test_take_damage(self):
        ana = make(hp=20)
        ana.take_damage(5)
        self.assertEqual(ana.hp, 15)
        ana.take_damage(50)
        self.assertEqual(ana.hp, 0)
        with self.assertRaises(ValueError):
            ana.take_damage(-1)

    def test_heal_returns_what_you_gained(self):
        ana = make(hp=20)
        ana.take_damage(5)
        self.assertEqual(ana.heal(3), 3)
        self.assertEqual(ana.heal(10), 2)
        self.assertEqual(ana.hp, 20)
        with self.assertRaises(ValueError):
            ana.heal(-1)

    def test_heal_does_nothing_when_down(self):
        ana = make()
        ana.hp = 0
        self.assertEqual(ana.heal(10), 0)
        self.assertEqual(ana.hp, 0)

    def test_from_line(self):
        b = Fighter.from_line("Brienne, 28, 16, longsword d8 3")
        self.assertEqual((b.name, b.max_hp, b.armor), ("Brienne", 28, 16))
        self.assertEqual(b.weapon, Weapon("longsword", 8, 3))

    def test_str_and_repr(self):
        ana = make(hp=20)
        ana.take_damage(5)
        self.assertEqual(str(ana), "Ana 15/20")
        self.assertEqual(repr(ana), "Fighter('Ana', hp=15, max_hp=20)")

    def test_attack_hits(self):
        bo = make("Bo", hp=20, armor=15)
        line = make().attack(bo, ScriptedDice(14, 5))
        self.assertEqual(line, "Ana -> Bo: sword 17 vs 15 HIT for 8 (20 -> 12)")

    def test_attack_hits_on_a_tie(self):
        bo = make("Bo", armor=15)
        self.assertIn("15 vs 15 HIT", make().attack(bo, ScriptedDice(12, 1)))

    def test_attack_misses_and_rolls_only_once(self):
        bo = make("Bo", hp=20, armor=15)
        dice = ScriptedDice(6, 8)
        self.assertEqual(make().attack(bo, dice), "Ana -> Bo: sword 9 vs 15 MISS")
        self.assertEqual(bo.hp, 20)
        self.assertEqual(len(dice), 1, "a miss shouldn't roll for damage")

    def test_attack_line_shows_real_hp(self):
        bo = make("Bo", hp=4, armor=10)
        line = make().attack(bo, ScriptedDice(20, 8))
        self.assertEqual(line, "Ana -> Bo: sword 23 vs 10 HIT for 11 (4 -> 0)")


class TestPart3Party(unittest.TestCase):
    def test_each_party_has_its_own_list(self):
        red, blue = Party("Red"), Party("Blue")
        red.add(make())
        self.assertEqual((len(red), len(blue)), (1, 0))

    def test_no_two_with_the_same_name(self):
        red = party("Red", make("Ana"))
        with self.assertRaises(ValueError):
            red.add(make("Ana"))
        self.assertEqual(len(red), 1)

    def test_members_is_a_tuple(self):
        ana, bo = make("Ana"), make("Bo")
        self.assertEqual(party("Red", ana, bo).members, (ana, bo))

    def test_standing_and_defeated(self):
        ana, bo = make("Ana"), make("Bo")
        red = party("Red", ana, bo)
        ana.hp = 0
        self.assertEqual(red.standing(), [bo])
        self.assertIs(red.is_defeated, False)
        bo.hp = 0
        self.assertIs(red.is_defeated, True)
        self.assertEqual(len(red), 2)

    def test_empty_party_is_defeated(self):
        self.assertIs(Party("Nobody").is_defeated, True)

    def test_from_lines_and_str(self):
        red = Party.from_lines("Red", ["Ana, 20, 12, sword d8 3", "Bo, 9, 10, club d4"])
        self.assertEqual(str(red), "Red: Ana 20/20, Bo 9/9")


class TestPart4Battle(unittest.TestCase):
    def test_pick_target(self):
        ana, bo, cy = make("Ana", hp=9), make("Bo", hp=5), make("Cy", hp=5)
        self.assertIs(Battle.pick_target([ana, bo, cy]), bo)

    def test_take_turns_stops_when_they_are_defeated(self):
        red = party("Red", make("Ana"), make("Bo"))
        blue = party("Blue", make("Cy", hp=4, armor=10))
        dice = ScriptedDice(20, 8)            # only one attack
        lines = Battle(red, blue, dice).take_turns(red, blue)
        self.assertEqual(lines, ["Ana -> Cy: sword 23 vs 10 HIT for 11 (4 -> 0)", "Cy is down!"])

    def test_draw(self):
        red, blue = party("Red", make("Ana")), party("Blue", make("Cy"))
        lines = Battle(red, blue, ScriptedDice(1, 1)).run(1)
        self.assertEqual(lines, [
            "=== Red vs Blue ===",
            "--- Round 1 ---",
            "Ana -> Cy: sword 4 vs 12 MISS",
            "Cy -> Ana: sword 4 vs 12 MISS",
            "Red: Ana 20/20",
            "Blue: Cy 20/20",
            "It's a draw.",
        ])


class TestSeededBattles(unittest.TestCase):
    """Whole battles, compared with the instructor's logs."""

    maxDiff = None

    def check(self, team_a, team_b, seed):
        a = load_party(HERE / "teams" / f"{team_a}.txt")
        b = load_party(HERE / "teams" / f"{team_b}.txt")
        log = HERE / "expected" / f"{team_a}_{team_b}_seed{seed}.txt"
        expected = log.read_text(encoding="utf-8").splitlines()
        self.assertEqual(Battle(a, b, Dice(seed)).run(), expected)

    def test_heroes_monsters_seed_1(self):
        self.check("heroes", "monsters", 1)

    def test_heroes_monsters_seed_2(self):
        self.check("heroes", "monsters", 2)

    def test_duel_monsters_seed_3(self):
        self.check("duel", "monsters", 3)


class TestMine(unittest.TestCase):
    """Part 5: write at least five tests of your own here."""

    # TODO: def test_something(self): ...


if __name__ == "__main__":
    unittest.main()
