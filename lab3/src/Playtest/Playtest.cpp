#include "Playtest/Playtest.h"
#include <algorithm>
#include <utility>
Playtest::Playtest(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Playtest::invitePlayers(const std::string& value) {
    if (value.empty() || std::find(testers_.begin(), testers_.end(), value) != testers_.end()) return false;
    testers_.push_back(value);
    return true;
}
bool Playtest::collectFeedback(int amount) {
    if (amount < 0 || testers_.empty()) return false;
    feedback_ += amount;
    active_ = feedback_ > 0;
    return active_;
}
int Playtest::testerCount() const noexcept { return static_cast<int>(testers_.size()); }
int Playtest::feedbackCount() const noexcept { return feedback_; }
bool Playtest::validate() const { return id_ >= 0 && !name_.empty(); }
int Playtest::getId() const noexcept { return id_; }
const std::string& Playtest::getName() const noexcept { return name_; }
bool Playtest::isActive() const noexcept { return active_; }
