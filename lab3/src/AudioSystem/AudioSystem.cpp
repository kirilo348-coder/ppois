#include "AudioSystem/AudioSystem.h"
#include <algorithm>
#include <utility>
AudioSystem::AudioSystem(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool AudioSystem::playTrack(const std::string& value) {
    if (value.empty() || std::find(tracks_.begin(), tracks_.end(), value) != tracks_.end()) return false;
    tracks_.push_back(value);
    return true;
}
bool AudioSystem::adjustMix(int amount) {
    constexpr int minimumMixLevel = 1;
    constexpr int maximumMixLevel = 100;
    if (amount < minimumMixLevel || amount > maximumMixLevel || tracks_.empty()) return false;
    mixAdjusted_ = true;
    active_ = true;
    return true;
}
int AudioSystem::trackCount() const noexcept { return static_cast<int>(tracks_.size()); }
bool AudioSystem::mixAdjusted() const noexcept { return mixAdjusted_; }
bool AudioSystem::validate() const { return id_ >= 0 && !name_.empty(); }
int AudioSystem::getId() const noexcept { return id_; }
const std::string& AudioSystem::getName() const noexcept { return name_; }
bool AudioSystem::isActive() const noexcept { return active_; }
