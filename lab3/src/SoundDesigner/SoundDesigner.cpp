#include "SoundDesigner/SoundDesigner.h"
#include <algorithm>
#include <utility>

SoundDesigner::SoundDesigner(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool SoundDesigner::mixSoundtrack(const std::string& value) {
    if (value.empty()
        || std::find(tracks_.begin(), tracks_.end(), value) != tracks_.end()) {
        return false;
    }
    tracks_.push_back(value);
    return true;
}

bool SoundDesigner::exportAudio(int amount) {
    if (amount != 1 || tracks_.empty()) {
        return false;
    }
    exported_ = true;
    active_ = true;
    return true;
}

int SoundDesigner::trackCount() const noexcept {
    return static_cast<int>(tracks_.size());
}

bool SoundDesigner::audioExported() const noexcept {
    return exported_;
}

bool SoundDesigner::validate() const {
    return id_ >= 0 && !name_.empty();
}

int SoundDesigner::getId() const noexcept { return id_; }
const std::string& SoundDesigner::getName() const noexcept { return name_; }
bool SoundDesigner::isActive() const noexcept { return active_; }
