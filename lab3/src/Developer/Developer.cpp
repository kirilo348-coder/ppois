#include "Developer/Developer.h"

#include <algorithm>
#include <utility>

Developer::Developer(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Developer::estimateTask(const std::string& value) {
    if (value.empty()
        || std::find(tasks_.begin(), tasks_.end(), value) != tasks_.end()) {
        return false;
    }
    tasks_.push_back(value);
    return true;
}

bool Developer::submitImplementation(int amount) {
    if (amount <= 0 || amount > static_cast<int>(tasks_.size())) {
        return false;
    }
    implementedTasks_ = amount;
    active_ = implementedTasks_ == static_cast<int>(tasks_.size());
    return active_;
}

bool Developer::estimateCompleteness() const noexcept {
    return active_;
}

int Developer::taskCount() const noexcept {
    return static_cast<int>(tasks_.size());
}

bool Developer::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Developer::getId() const noexcept {
    return id_;
}

const std::string& Developer::getName() const noexcept {
    return name_;
}

bool Developer::isActive() const noexcept {
    return active_;
}
