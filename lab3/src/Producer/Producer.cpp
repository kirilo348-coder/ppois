#include "Producer/Producer.h"
#include <algorithm>
#include <utility>
Producer::Producer(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Producer::prioritizeBacklog(const std::string& value) {
    if (value.empty() || std::find(backlog_.begin(), backlog_.end(), value) != backlog_.end()) return false;
    backlog_.push_back(value);
    return true;
}
bool Producer::trackRelease(int amount) {
    if (amount != 1 || backlog_.empty()) return false;
    releaseTracked_ = true;
    active_ = true;
    return true;
}
int Producer::backlogSize() const noexcept { return static_cast<int>(backlog_.size()); }
bool Producer::releaseTracked() const noexcept { return releaseTracked_; }
bool Producer::validate() const { return id_ >= 0 && !name_.empty(); }
int Producer::getId() const noexcept { return id_; }
const std::string& Producer::getName() const noexcept { return name_; }
bool Producer::isActive() const noexcept { return active_; }
