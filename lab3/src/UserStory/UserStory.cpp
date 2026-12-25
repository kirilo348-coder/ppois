#include "UserStory/UserStory.h"
#include <algorithm>
#include <utility>
UserStory::UserStory(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool UserStory::refineStory(const std::string& value) {
    if (value.empty() || std::find(stories_.begin(), stories_.end(), value) != stories_.end()) return false;
    stories_.push_back(value);
    return true;
}
bool UserStory::acceptStory(int amount) {
    if (amount <= 0 || amount != static_cast<int>(stories_.size())) return false;
    accepted_ = true;
    active_ = true;
    return true;
}
int UserStory::storyCount() const noexcept { return static_cast<int>(stories_.size()); }
bool UserStory::allAccepted() const noexcept { return accepted_; }
bool UserStory::validate() const { return id_ >= 0 && !name_.empty(); }
int UserStory::getId() const noexcept { return id_; }
const std::string& UserStory::getName() const noexcept { return name_; }
bool UserStory::isActive() const noexcept { return active_; }
