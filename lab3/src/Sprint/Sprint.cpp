#include "Sprint/Sprint.h"
#include <utility>
Sprint::Sprint(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Sprint::startSprint(const std::string& value) {
    if (value.empty() || running_ || completed_) return false;
    name_ = value;
    running_ = true;
    return true;
}
bool Sprint::closeSprint(int amount) {
    if (amount != 1 || !running_) return false;
    running_ = false;
    completed_ = true;
    active_ = true;
    return true;
}
bool Sprint::isRunning() const noexcept { return running_; }
bool Sprint::isCompleted() const noexcept { return completed_; }
bool Sprint::validate() const { return id_ >= 0 && !name_.empty(); }
int Sprint::getId() const noexcept { return id_; }
const std::string& Sprint::getName() const noexcept { return name_; }
bool Sprint::isActive() const noexcept { return active_; }
