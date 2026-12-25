#include "Enemy/Enemy.h"
#include <utility>
Enemy::Enemy(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Enemy::chooseBehavior(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    behaviorChosen_ = true;
    return true;
}
bool Enemy::spawnEnemy(int amount) {
    constexpr int maximumEnemyCount = 10000;
    if (amount <= 0 || amount > maximumEnemyCount || !behaviorChosen_) return false;
    enemyCount_ += amount;
    active_ = true;
    return true;
}
int Enemy::spawnedEnemies() const noexcept { return enemyCount_; }
bool Enemy::behaviorChosen() const noexcept { return behaviorChosen_; }
bool Enemy::validate() const { return id_ >= 0 && !name_.empty(); }
int Enemy::getId() const noexcept { return id_; }
const std::string& Enemy::getName() const noexcept { return name_; }
bool Enemy::isActive() const noexcept { return active_; }
