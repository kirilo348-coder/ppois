#include "PhysicsSystem/PhysicsSystem.h"
#include <utility>
PhysicsSystem::PhysicsSystem(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool PhysicsSystem::simulateStep(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool PhysicsSystem::resolveCollision(int amount) {
    if (amount <= 0) return false;
    constexpr int maximumCollisionSteps = 100000;
    if (amount > maximumCollisionSteps) return false;
    steps_ += amount;
    collisionsResolved_ += amount;
    active_ = true;
    return true;
}
int PhysicsSystem::simulationSteps() const noexcept { return steps_; }
int PhysicsSystem::collisionResolutions() const noexcept { return collisionsResolved_; }
bool PhysicsSystem::validate() const { return id_ >= 0 && !name_.empty(); }
int PhysicsSystem::getId() const noexcept { return id_; }
const std::string& PhysicsSystem::getName() const noexcept { return name_; }
bool PhysicsSystem::isActive() const noexcept { return active_; }
