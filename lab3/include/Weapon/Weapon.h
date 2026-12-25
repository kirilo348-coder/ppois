#pragma once

#include <string>

class Weapon {
public:
    Weapon(int id = 0, std::string name = "Weapon");
    bool reloadWeapon(const std::string& value);
    bool upgradeWeapon(int amount);
    int ammunition() const noexcept;
    int upgradeLevel() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int ammunition_{0};
    int upgradeLevel_{0};
};
