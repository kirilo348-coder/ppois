#include "Character/Character.h"
#include <algorithm>
#include <utility>
Character::Character(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Character::trainAbility(const std::string& value) {
    if (value.empty() || std::find(abilities_.begin(), abilities_.end(), value) != abilities_.end()) return false;
    abilities_.push_back(value);
    return true;
}
bool Character::levelUp(int amount) {
    constexpr int maximumLevel = 100;
    if (amount <= 0 || amount + level_ > maximumLevel || abilities_.empty()) return false;
    level_ += amount;
    active_ = true;
    return true;
}
int Character::abilityCount() const noexcept { return static_cast<int>(abilities_.size()); }
int Character::level() const noexcept { return level_; }
bool Character::validate() const { return id_ >= 0 && !name_.empty(); }
int Character::getId() const noexcept { return id_; }
const std::string& Character::getName() const noexcept { return name_; }
bool Character::isActive() const noexcept { return active_; }
