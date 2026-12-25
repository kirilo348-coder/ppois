#pragma once

#include <string>

class Enemy {
public:
    Enemy(int id = 0, std::string name = "Enemy");
    bool chooseBehavior(const std::string& value);
    bool spawnEnemy(int amount);
    int spawnedEnemies() const noexcept;
    bool behaviorChosen() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int enemyCount_{0};
    bool behaviorChosen_{false};
};
