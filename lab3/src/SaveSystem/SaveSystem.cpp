#include "SaveSystem/SaveSystem.h"
#include <algorithm>
#include <utility>
SaveSystem::SaveSystem(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool SaveSystem::saveProfile(const std::string& value) {
    if (value.empty() || std::find(saves_.begin(), saves_.end(), value) != saves_.end()) return false;
    saves_.push_back(value);
    return true;
}
bool SaveSystem::restoreProfile(int amount) {
    constexpr int maximumSaveSlots = 100;
    if (amount <= 0 || amount > maximumSaveSlots || saves_.empty()) return false;
    restored_ = true;
    active_ = true;
    return true;
}
int SaveSystem::slotCount() const noexcept { return static_cast<int>(saves_.size()); }
bool SaveSystem::profileRestored() const noexcept { return restored_; }
bool SaveSystem::validate() const { return id_ >= 0 && !name_.empty(); }
int SaveSystem::getId() const noexcept { return id_; }
const std::string& SaveSystem::getName() const noexcept { return name_; }
bool SaveSystem::isActive() const noexcept { return active_; }
