// Game.cpp — provided.

#include "Game.h"

#include "ArenaView.h"
#include "Battle.h"
#include "Console.h"
#include "Dice.h"
#include "LogView.h"
#include "TeamFile.h"

#include <chrono>
#include <cstdlib>
#include <memory>
#include <random>
#include <vector>

namespace {

[[noreturn]] void fail(const std::string& msg) {
    printError(msg);
    printUsage();
    std::exit(1);
}

int toInt(const std::string& flag, const std::string& text) {
    try {
        size_t used = 0;
        int n = std::stoi(text, &used);
        if (used == text.size() && n >= 0)
            return n;
    } catch (const std::exception&) {
    }
    fail("'" + flag + "' needs a whole number, not '" + text + "'");
}

}  // namespace

Options parseOptions(int argc, char* argv[]) {
    Options opt;
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.size() == 1 && args[0] == "--test") {
        opt.runTests = true;
        return opt;
    }
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto value = [&]() -> std::string {
            if (i + 1 >= args.size())
                fail("'" + a + "' needs a value");
            return args[++i];
        };
        if (a == "--seed") {
            opt.seed = static_cast<unsigned>(toInt(a, value()));
            opt.seedGiven = true;
        } else if (a == "--rounds") {
            opt.rounds = toInt(a, value());
        } else if (a == "--speed") {
            opt.speedMs = toInt(a, value());
        } else if (a == "--animate") {
            opt.animate = true;
        } else if (a == "--play") {
            opt.play = true;
        } else if (a == "--hotseat") {
            opt.hotseat = true;
        } else if (!a.empty() && a[0] == '-') {
            fail("unknown option '" + a + "'");
        } else if (opt.teamFile.empty()) {
            opt.teamFile = a;
        } else {
            fail("only one team file, please ('" + a + "')");
        }
    }
    if (opt.teamFile.empty())
        fail("a team file is required");
    if (opt.hotseat && !opt.play)
        fail("--hotseat goes with --play");
    if (!opt.seedGiven)
        opt.seed = std::random_device{}();
    return opt;
}

std::string playGame(const Options& opt, std::ostream& out) {
    auto [first, second] = loadTeams(opt.teamFile);

    if (opt.play) {
        first.setController(std::make_unique<HumanController>(opt.hotseat ? "Player 1" : "You"));
        if (opt.hotseat)
            second.setController(std::make_unique<HumanController>("Player 2"));
    }

    RandomDice dice(opt.seed);
    std::unique_ptr<BattleView> view;
    if (opt.animate || opt.play)
        view = std::make_unique<ArenaView>(std::chrono::milliseconds(opt.speedMs), out);
    else
        view = std::make_unique<LogView>(out);

    out << "Seed: " << opt.seed << "\n";
    Battle battle(std::move(first), std::move(second), dice, *view);
    return battle.run(opt.rounds);
}
