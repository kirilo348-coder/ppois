#pragma once

#include <string>

class ParticleEffect {
public:
    ParticleEffect(int id = 0, std::string name = "ParticleEffect");
    bool emitParticles(const std::string& value);
    bool tuneEffect(int amount);
    int particleCount() const noexcept;
    bool effectTuned() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int particles_{0};
    bool tuned_{false};
};
