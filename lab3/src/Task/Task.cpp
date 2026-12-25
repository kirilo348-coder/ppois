#include "Task/Task.h"
#include <algorithm>
#include <utility>
Task::Task(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Task::assignTask(const std::string& value) {
    if (value.empty() || std::find(tasks_.begin(), tasks_.end(), value) != tasks_.end()) return false;
    tasks_.push_back(value);
    return true;
}
bool Task::completeTask(int amount) {
    if (amount <= 0 || amount > static_cast<int>(tasks_.size()) || completedTasks_ >= static_cast<int>(tasks_.size())) return false;
    completedTasks_ = amount;
    active_ = completedTasks_ == static_cast<int>(tasks_.size());
    return true;
}
int Task::taskCount() const noexcept { return static_cast<int>(tasks_.size()); }
int Task::completedTaskCount() const noexcept { return completedTasks_; }
bool Task::validate() const { return id_ >= 0 && !name_.empty(); }
int Task::getId() const noexcept { return id_; }
const std::string& Task::getName() const noexcept { return name_; }
bool Task::isActive() const noexcept { return active_; }
