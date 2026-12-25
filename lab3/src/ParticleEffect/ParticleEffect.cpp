#include "ParticleEffect/ParticleEffect.h"
#include <utility>
ParticleEffect::ParticleEffect(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool ParticleEffect::emitParticles(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool ParticleEffect::tuneEffect(int amount) {
    constexpr int maximumParticles = 100000;
    if (amount <= 0 || amount > maximumParticles) return false;
    particles_ = amount;
    tuned_ = true;
    active_ = true;
    return true;
}
int ParticleEffect::particleCount() const noexcept { return particles_; }
bool ParticleEffect::effectTuned() const noexcept { return tuned_; }
bool ParticleEffect::validate() const { return id_ >= 0 && !name_.empty(); }
int ParticleEffect::getId() const noexcept { return id_; }
const std::string& ParticleEffect::getName() const noexcept { return name_; }
bool ParticleEffect::isActive() const noexcept { return active_; }
