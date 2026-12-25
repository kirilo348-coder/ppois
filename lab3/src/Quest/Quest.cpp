#include "Quest/Quest.h"
#include <algorithm>
#include <utility>
Quest::Quest(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Quest::activateQuest(const std::string& value) {
    if (value.empty() || std::find(quests_.begin(), quests_.end(), value) != quests_.end()) return false;
    quests_.push_back(value);
    return true;
}
bool Quest::rewardPlayer(int amount) {
    constexpr int maximumReward = 100000;
    if (amount <= 0 || amount > maximumReward || quests_.empty()) return false;
    rewards_ += amount;
    active_ = true;
    return true;
}
int Quest::questCount() const noexcept { return static_cast<int>(quests_.size()); }
int Quest::rewardPoints() const noexcept { return rewards_; }
bool Quest::validate() const { return id_ >= 0 && !name_.empty(); }
int Quest::getId() const noexcept { return id_; }
const std::string& Quest::getName() const noexcept { return name_; }
bool Quest::isActive() const noexcept { return active_; }
