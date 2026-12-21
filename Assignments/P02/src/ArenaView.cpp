// ArenaView.cpp — provided. The FTXUI drawing code for --animate and --play.
//
// FTXUI builds a picture out of "Elements": text("hi"), vbox({...}) stacks
// them vertically, hbox({...}) side by side, border and window draw boxes,
// gauge(0.75) draws a bar 75% full. Render() lays them out on a Screen,
// and ToString() turns the Screen into text we can print.
//
// Everything FTXUI is written ftxui::something, so its names can't clash
// with ours.

#include "ArenaView.h"

#include "Battle.h"
#include "Character.h"
#include "LogView.h"

#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

#include <string>
#include <thread>

namespace {

ftxui::Color hpColor(const Character& c) {
    const double fraction = c.maxHp() > 0 ? static_cast<double>(c.hp()) / c.maxHp() : 0.0;
    if (fraction > 0.5)
        return ftxui::Color::Green;
    if (fraction > 0.25)
        return ftxui::Color::Yellow;
    return ftxui::Color::Red;
}

ftxui::Element hpBar(const Character& c, int width) {
    const float fraction = c.maxHp() > 0 ? static_cast<float>(c.hp()) / c.maxHp() : 0.0f;
    return ftxui::hbox({
        ftxui::text("HP "),
        ftxui::gauge(fraction) | ftxui::color(hpColor(c)) |
            ftxui::size(ftxui::WIDTH, ftxui::EQUAL, width),
        ftxui::text(" " + std::to_string(c.hp()) + "/" + std::to_string(c.maxHp())),
    });
}

// A character's portrait in a titled box, with its kind and HP below.
ftxui::Element card(const Character& c) {
    ftxui::Elements art;
    for (const std::string& line : c.portrait())
        art.push_back(ftxui::text(line));
    ftxui::Element box = ftxui::window(ftxui::text(" " + c.name() + " "), ftxui::vbox(art));
    if (!c.isAlive())
        box = box | ftxui::dim;
    return ftxui::vbox({
               box,
               ftxui::text(" " + c.kind() + " · AC " + std::to_string(c.armorClass())),
               hpBar(c, 8),
           }) |
           ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 24);
}

// The middle column: what happened, as a big arrow.
ftxui::Element middle(const Event& e) {
    std::string word;
    std::string arrow = "═══════════▶";
    ftxui::Color tint = ftxui::Color::White;
    switch (e.kind) {
        case EventKind::Attack:
            word = e.critical ? "CRITICAL HIT!" : e.success ? "HIT" : "BLOCKED";
            tint = e.critical ? ftxui::Color::Red : e.success ? ftxui::Color::Yellow
                                                              : ftxui::Color::GrayDark;
            break;
        case EventKind::Save:
            word = e.success ? "SAVED" : "FAILED";
            tint = e.success ? ftxui::Color::GrayDark : ftxui::Color::Red;
            break;
        case EventKind::Heal:
            word = "+" + std::to_string(e.amount) + " HP";
            arrow = "✚ ✚ ✚ ✚ ✚ ✚";
            tint = ftxui::Color::Cyan;
            break;
        case EventKind::Fall:
            word = "FALLS!";
            arrow = "✖ ✖ ✖ ✖ ✖ ✖";
            tint = ftxui::Color::Red;
            break;
        default:
            break;
    }
    return ftxui::vbox({
               ftxui::filler(),
               ftxui::text(e.what) | ftxui::bold | ftxui::center,
               ftxui::text(arrow) | ftxui::color(tint) | ftxui::center,
               ftxui::text(word) | ftxui::bold | ftxui::color(tint) | ftxui::center,
               ftxui::filler(),
           }) |
           ftxui::flex;
}

// Both teams, one line per character.
ftxui::Element roster(const Team& team) {
    ftxui::Elements rows{ftxui::text(team.name()) | ftxui::bold};
    for (const Character* c : team.members()) {
        ftxui::Element row = ftxui::hbox({
            ftxui::text(c->name()) | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 11),
            ftxui::text(c->kind()) | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 10),
            hpBar(*c, 6),
        });
        rows.push_back(c->isAlive() ? row : row | ftxui::dim);
    }
    return ftxui::vbox(rows) | ftxui::flex;
}

}  // namespace

ArenaView::ArenaView(std::chrono::milliseconds delay, std::ostream& out)
    : delay_(delay), out_(out) {}

void ArenaView::show(const Event& e, const Battle& battle) {
    // The stage: who is doing what to whom.
    ftxui::Element stage;
    if (e.actor && e.target && e.kind != EventKind::Fall) {
        stage = ftxui::hbox({card(*e.actor), middle(e), card(*e.target)});
    } else if (e.kind == EventKind::Fall && e.target) {
        stage = ftxui::hbox({ftxui::filler(), card(*e.target), middle(e), ftxui::filler()});
    } else if (e.actor) {
        stage = ftxui::hbox({card(*e.actor), middle(e), ftxui::filler()});
    } else {
        stage = ftxui::text(describe(e)) | ftxui::bold | ftxui::center;
    }

    std::string title = battle.round() > 0 ? "ROUND " + std::to_string(battle.round()) : "PARTY BATTLE";
    ftxui::Element frame = ftxui::vbox({
        ftxui::hbox({
            ftxui::text(" " + title + " ") | ftxui::bold | ftxui::inverted,
            ftxui::filler(),
            ftxui::text(battle.teamA().name() + "  vs  " + battle.teamB().name() + " "),
        }),
        ftxui::separatorEmpty(),
        stage,
        ftxui::separatorEmpty(),
        ftxui::paragraph(describe(e)),
        ftxui::separator(),
        ftxui::hbox({roster(battle.teamA()), ftxui::separator(), roster(battle.teamB())}),
    }) | ftxui::border;

    auto screen = ftxui::Screen::Create(ftxui::Dimension::Fixed(80), ftxui::Dimension::Fit(frame));
    ftxui::Render(screen, frame);
    out_ << "\033[2J\033[H" << screen.ToString() << std::endl;   // clear, then draw
    if (e.kind != EventKind::Start)
        std::this_thread::sleep_for(delay_);
}
