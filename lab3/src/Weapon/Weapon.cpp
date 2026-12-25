#include "Weapon/Weapon.h"
#include <utility>
Weapon::Weapon(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Weapon::reloadWeapon(const std::string& value) {
    if (value.empty()) return false;
    constexpr int defaultMagazine = 30;
    name_ = value;
    ammunition_ = defaultMagazine;
    return true;
}
bool Weapon::upgradeWeapon(int amount) {
    constexpr int maximumUpgradeLevel = 10;
    if (amount <= 0 || amount > maximumUpgradeLevel || ammunition_ <= 0) return false;
    upgradeLevel_ += amount;
    active_ = upgradeLevel_ <= maximumUpgradeLevel;
    return active_;
}
int Weapon::ammunition() const noexcept { return ammunition_; }
int Weapon::upgradeLevel() const noexcept { return upgradeLevel_; }
bool Weapon::validate() const { return id_ >= 0 && !name_.empty(); }
int Weapon::getId() const noexcept { return id_; }
const std::string& Weapon::getName() const noexcept { return name_; }
bool Weapon::isActive() const noexcept { return active_; }
