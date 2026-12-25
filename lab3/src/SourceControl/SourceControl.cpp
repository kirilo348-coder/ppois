#include "SourceControl/SourceControl.h"
#include <utility>
SourceControl::SourceControl(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool SourceControl::commitChanges(const std::string& value) {
    if (value.empty()) return false;
    ++commits_;
    name_ = value;
    return true;
}
bool SourceControl::tagRelease(int amount) {
    if (amount != 1 || commits_ == 0) return false;
    tagged_ = true;
    active_ = true;
    return true;
}
int SourceControl::commitCount() const noexcept { return commits_; }
bool SourceControl::releaseTagged() const noexcept { return tagged_; }
bool SourceControl::validate() const { return id_ >= 0 && !name_.empty(); }
int SourceControl::getId() const noexcept { return id_; }
const std::string& SourceControl::getName() const noexcept { return name_; }
bool SourceControl::isActive() const noexcept { return active_; }
