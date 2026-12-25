#pragma once

#include <string>
#include <vector>

class Character {
public:
    Character(int id = 0, std::string name = "Character");
    bool trainAbility(const std::string& value);
    bool levelUp(int amount);
    int abilityCount() const noexcept;
    int level() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> abilities_;
    int level_{1};
};
