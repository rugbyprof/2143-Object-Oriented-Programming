// Team.cpp — YOU implement the functions marked TODO.

#include "Team.h"

#include <iomanip>
#include <utility>

Team::Team(std::string name, std::unique_ptr<Controller> controller)
    : name_(std::move(name)), controller_(std::move(controller)) {
    if (!controller_)
        controller_ = std::make_unique<AIController>();
}

const std::string& Team::name() const { return name_; }
int Team::size() const { return static_cast<int>(members_.size()); }

Controller& Team::controller() { return *controller_; }


void Team::setController(std::unique_ptr<Controller> controller) {
    if (controller)
        controller_ = std::move(controller);
}

void Team::add(std::unique_ptr<Character> c) {
    if (c)
        members_.push_back(std::move(c));   // unique_ptr can only be MOVED in
}

std::vector<Character*> Team::members() const {
    std::vector<Character*> list;
    // TODO: .get() gives the raw pointer a unique_ptr holds
    return list;
}

std::vector<Character*> Team::living() const {
    std::vector<Character*> list;
    // TODO
    return list;
}

bool Team::isDefeated() const {
    return false;   // TODO
}

bool Team::contains(const Character& c) const {
    (void)c;
    return false;   // TODO: compare addresses
}

std::ostream& operator<<(std::ostream& os, const Team& team) {
    (void)team;
    return os;   // TODO
}
