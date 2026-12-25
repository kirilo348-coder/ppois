#pragma once

#include <string>

class PhysicsSystem {
public:
    PhysicsSystem(int id = 0, std::string name = "PhysicsSystem");
    bool simulateStep(const std::string& value);
    bool resolveCollision(int amount);
    int simulationSteps() const noexcept;
    int collisionResolutions() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int steps_{0};
    int collisionsResolved_{0};
};
