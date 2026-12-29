"""Tests for Worksheet 12. Add yours to TestMine, at the bottom."""

import unittest
from dataclasses import FrozenInstanceError

from w12 import Basket, Muffin, MuffinBox, Tire


class Q2Basket(unittest.TestCase):
    def test_owner(self):
        self.assertEqual(Basket("Ana").owner, "Ana")

    def test_add_and_len(self):
        b = Basket("Ana")
        b.add("apple")
        b.add("pear")
        self.assertEqual(b.fruit, ["apple", "pear"])
        self.assertEqual(len(b), 2)

    def test_every_basket_has_its_own_fruit(self):
        a, b = Basket("Ana"), Basket("Bo")
        a.add("apple")
        self.assertEqual(b.fruit, [])

    def test_str(self):
        b = Basket("Ana")
        b.add("apple")
        b.add("pear")
        self.assertEqual(str(b), "Ana: apple, pear")


class Q3Tire(unittest.TestCase):
    def test_starts_at_60(self):
        self.assertEqual(Tire().psi, 60)

    def test_edges_are_allowed(self):
        self.assertEqual(Tire(0).psi, 0)
        self.assertEqual(Tire(90).psi, 90)

    def test_bad_start(self):
        for psi in (-1, 91):
            with self.assertRaises(ValueError):
                Tire(psi)

    def test_bad_value_changes_nothing(self):
        t = Tire(50)
        with self.assertRaises(ValueError):
            t.psi = 200
        self.assertEqual(t.psi, 50)

    def test_pump(self):
        t = Tire(50)
        self.assertEqual(t.pump(5), 60)
        self.assertEqual(t.psi, 60)

    def test_pump_too_much(self):
        t = Tire(88)
        with self.assertRaises(ValueError):
            t.pump(2)
        self.assertEqual(t.psi, 88)

    def test_is_flat(self):
        self.assertIs(Tire(19).is_flat, True)
        self.assertIs(Tire(20).is_flat, False)

    def test_is_flat_has_no_setter(self):
        t = Tire()
        with self.assertRaises(AttributeError):
            t.is_flat = True

    def test_str(self):
        self.assertEqual(str(Tire(60)), "60 psi")
        self.assertEqual(str(Tire(12)), "12 psi (flat)")


class Q4Muffin(unittest.TestCase):
    def test_fields(self):
        m = Muffin("lemon", 250)
        self.assertEqual((m.flavor, m.cents, m.count), ("lemon", 250, 1))

    def test_equal(self):
        self.assertEqual(Muffin("lemon", 250), Muffin("lemon", 250, 1))

    def test_frozen(self):
        m = Muffin("lemon", 250)
        with self.assertRaises(FrozenInstanceError):
            m.cents = 1

    def test_from_text(self):
        self.assertEqual(Muffin.from_text("lemon, 250, 3"), Muffin("lemon", 250, 3))
        self.assertEqual(Muffin.from_text(" blue berry , 300"), Muffin("blue berry", 300))

    def test_from_text_uses_cls(self):
        class MiniMuffin(Muffin):
            pass
        self.assertIs(type(MiniMuffin.from_text("oat, 100")), MiniMuffin)

    def test_total(self):
        self.assertEqual(Muffin("lemon", 250, 3).total, 750)


class Q5MuffinBox(unittest.TestCase):
    def setUp(self):
        self.box = MuffinBox("Monday")
        self.box.add(Muffin("lemon", 250, 3))
        self.box.add(Muffin("oat", 200, 2))
        self.box.add(Muffin("corn", 200))

    def test_label(self):
        self.assertEqual(self.box.label, "Monday")

    def test_len_counts_muffins(self):
        self.assertEqual(len(self.box), 6)

    def test_total(self):
        self.assertEqual(self.box.total, 1350)

    def test_cheapest_and_first_in_a_tie(self):
        self.assertEqual(self.box.cheapest().flavor, "oat")

    def test_empty(self):
        box = MuffinBox("Tuesday")
        self.assertEqual((len(box), box.total), (0, 0))
        with self.assertRaises(ValueError):
            box.cheapest()


class TestMine(unittest.TestCase):
    """Question 6: write two tests of your own here."""


if __name__ == "__main__":
    unittest.main()
