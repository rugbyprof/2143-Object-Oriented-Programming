"""Run one battle. PROVIDED: read it, but don't change it.

    python3 main.py teams/heroes.txt teams/monsters.txt --seed 1
"""

import argparse
from pathlib import Path

from arena import Battle, Party
from dice import Dice


def load_party(path):
    """Read a team file. The first line is the name, then one fighter a line."""
    text = Path(path).read_text(encoding="utf-8")
    lines = [line.strip() for line in text.splitlines()]
    lines = [line for line in lines if line and not line.startswith("#")]
    return Party.from_lines(lines[0], lines[1:])


def main():
    parser = argparse.ArgumentParser(description="Run one Battle Arena battle.")
    parser.add_argument("team_a")
    parser.add_argument("team_b")
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--rounds", type=int, default=20)
    args = parser.parse_args()

    battle = Battle(load_party(args.team_a), load_party(args.team_b), Dice(args.seed))
    for line in battle.run(args.rounds):
        print(line)


if __name__ == "__main__":
    main()
