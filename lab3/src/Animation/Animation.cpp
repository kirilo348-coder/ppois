#include "Animation/Animation.h"
#include <utility>
Animation::Animation(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Animation::blendAnimation(const std::string& value) {
    if (value.empty()) return false;
    blend_ = value;
    return true;
}
bool Animation::validateLoop(int amount) {
    if (amount != 1 || blend_.empty()) return false;
    loopValid_ = true;
    active_ = true;
    return true;
}
bool Animation::blendSet() const noexcept { return !blend_.empty(); }
bool Animation::loopValid() const noexcept { return loopValid_; }
bool Animation::validate() const { return id_ >= 0 && !name_.empty(); }
int Animation::getId() const noexcept { return id_; }
const std::string& Animation::getName() const noexcept { return name_; }
bool Animation::isActive() const noexcept { return active_; }
