#include "Milestone/Milestone.h"
#include <utility>
Milestone::Milestone(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Milestone::setDeadline(const std::string& value) {
    if (value.empty()) return false;
    deadline_ = value;
    return true;
}
bool Milestone::checkMilestone(int amount) {
    if (amount != 1 || deadline_.empty()) return false;
    checked_ = true;
    active_ = true;
    return true;
}
bool Milestone::deadlineSet() const noexcept { return !deadline_.empty(); }
bool Milestone::milestoneChecked() const noexcept { return checked_; }
bool Milestone::validate() const { return id_ >= 0 && !name_.empty(); }
int Milestone::getId() const noexcept { return id_; }
const std::string& Milestone::getName() const noexcept { return name_; }
bool Milestone::isActive() const noexcept { return active_; }
