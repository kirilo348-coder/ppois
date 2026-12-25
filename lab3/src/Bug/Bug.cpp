#include "Bug/Bug.h"
#include <algorithm>
#include <utility>
Bug::Bug(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Bug::reproduceBug(const std::string& value) {
    if (value.empty() || std::find(openBugs_.begin(), openBugs_.end(), value) != openBugs_.end()) return false;
    openBugs_.push_back(value);
    return true;
}
bool Bug::closeBug(int amount) {
    if (amount <= 0 || amount > static_cast<int>(openBugs_.size())) return false;
    closedBugs_ += amount;
    if (amount == static_cast<int>(openBugs_.size())) openBugs_.clear();
    active_ = openBugs_.empty();
    return true;
}
int Bug::openBugCount() const noexcept { return static_cast<int>(openBugs_.size()); }
int Bug::closedBugCount() const noexcept { return closedBugs_; }
bool Bug::validate() const { return id_ >= 0 && !name_.empty(); }
int Bug::getId() const noexcept { return id_; }
const std::string& Bug::getName() const noexcept { return name_; }
bool Bug::isActive() const noexcept { return active_; }
