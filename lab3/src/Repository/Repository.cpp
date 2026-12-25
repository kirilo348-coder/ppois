#include "Repository/Repository.h"
#include <algorithm>
#include <utility>
Repository::Repository(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Repository::createBranch(const std::string& value) {
    if (value.empty() || std::find(branches_.begin(), branches_.end(), value) != branches_.end()) return false;
    branches_.push_back(value);
    return true;
}
bool Repository::mergeChanges(int amount) {
    if (amount <= 0 || branches_.empty()) return false;
    mergeCount_ += amount;
    active_ = true;
    return true;
}
int Repository::branchCount() const noexcept { return static_cast<int>(branches_.size()); }
int Repository::mergeCount() const noexcept { return mergeCount_; }
bool Repository::validate() const { return id_ >= 0 && !name_.empty(); }
int Repository::getId() const noexcept { return id_; }
const std::string& Repository::getName() const noexcept { return name_; }
bool Repository::isActive() const noexcept { return active_; }
