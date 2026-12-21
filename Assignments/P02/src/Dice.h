#pragma once

#include <random>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Dice — every random number in the game comes from here.  (provided)
//
//   int r = dice.d20();          // 1..20         recorded as  d20=14
//   int dmg = dice.roll(2, 8);   // sum of 2d8    recorded as  2d8=11
//   int pick = dice.roll(3);     // 1..3          recorded as  d3=2
//
// Every roll is RECORDED. Battle prints the rolls behind each event in
// the log, like  [d20=14 2d8=11],  so when your log differs from the
// expected one you can see exactly which roll went differently.
//
// Dice is abstract. roll() is written once, here, and calls the pure
// virtual rollOne() for each die:
//   RandomDice    a seeded random engine: the real game
//   ScriptedDice  returns numbers you choose: for tests
// Game code only ever sees a Dice&, so a test can hand it ScriptedDice
// and check an exact result. (Same Template Method idea as P03's
// PixelFilter, and the same "pass in the dependency" idea as Python
// Lesson 8.)
// -----------------------------------------------------------------------
class Dice {
public:
    virtual ~Dice() = default;

    int roll(int sides);               // one die: 1..sides
    int roll(int count, int sides);    // the sum of 'count' dice
    int d20() { return roll(20); }

    // The rolls made since the last call, oldest first; clears the list.
    std::vector<std::string> takeHistory();

protected:
    virtual int rollOne(int sides) = 0;

private:
    std::vector<std::string> history_;
};

// The real game. The same seed gives the same battle on every computer:
// std::mt19937's output is identical everywhere, so we use it directly.
// (std::uniform_int_distribution is NOT: Mac and Windows/Linux standard
// libraries produce different numbers from it.)
class RandomDice : public Dice {
public:
    explicit RandomDice(unsigned seed);

protected:
    int rollOne(int sides) override;

private:
    std::mt19937 engine_;
};

// For tests: returns the given numbers, in order.
//   ScriptedDice dice({20, 5, 6});   // d20 = 20, then 5, then 6
// Throws std::logic_error if it runs out, or if a number doesn't fit the
// die (a 9 for a d8), so a test can't silently use the wrong numbers.
class ScriptedDice : public Dice {
public:
    explicit ScriptedDice(std::vector<int> values);
    int remaining() const;

protected:
    int rollOne(int sides) override;

private:
    std::vector<int> values_;
    size_t next_ = 0;
};
