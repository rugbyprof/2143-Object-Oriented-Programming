// LogView.cpp — provided. This IS the log format; don't change it.

#include "LogView.h"

#include "Character.h"

#include <sstream>

namespace {

std::string hpChange(const Event& e) {
    return "(" + e.target->name() + " " + std::to_string(e.hpBefore) + " -> " +
           std::to_string(e.hpAfter) + ")";
}

}  // namespace

std::string describe(const Event& e) {
    std::ostringstream out;
    switch (e.kind) {
        case EventKind::Start:
            out << "=== " << e.what << " ===";
            break;
        case EventKind::Initiative:
            out << "Initiative: " << e.what;
            break;
        case EventKind::Round:
            out << "--- Round " << e.amount << " ---";
            break;
        case EventKind::Attack:
            out << e.actor->name() << " -> " << e.target->name() << ": " << e.what << " "
                << e.total << " vs AC " << e.against << " "
                << (e.critical ? "CRIT" : e.success ? "HIT" : "MISS");
            if (e.success)
                out << ", " << e.amount << " " << toString(e.type) << " " << hpChange(e);
            break;
        case EventKind::Save:
            out << e.actor->name() << " -> " << e.target->name() << ": " << e.what << ", save "
                << e.total << " vs DC " << e.against << " " << (e.success ? "SAVED" : "FAILED");
            if (e.amount > 0)
                out << ", " << e.amount << " " << toString(e.type) << " " << hpChange(e);
            else
                out << ", no damage";
            break;
        case EventKind::Heal:
            out << e.actor->name() << " -> " << e.target->name() << ": " << e.what << " heals "
                << e.amount << " " << hpChange(e);
            break;
        case EventKind::Ability:
            out << e.actor->name() << ": " << e.what;
            break;
        case EventKind::Recharge:
            out << e.actor->name() << ": " << e.what << " recharge " << e.roll << " "
                << (e.success ? "READY" : "not ready");
            break;
        case EventKind::Fall:
            out << e.target->name() << " falls!";
            break;
        case EventKind::Victory:
            out << "=== " << e.what << " wins in round " << e.amount << " ===";
            break;
        case EventKind::Draw:
            out << "=== Draw after " << e.amount << " rounds ===";
            break;
    }
    if (!e.rolls.empty()) {
        out << "  [";
        for (size_t i = 0; i < e.rolls.size(); ++i)
            out << (i ? " " : "") << e.rolls[i];
        out << "]";
    }
    return out.str();
}

LogView::LogView(std::ostream& out) : out_(out) {}

void LogView::show(const Event& event, const Battle&) {
    out_ << describe(event) << "\n";
}
