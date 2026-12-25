#include "Animator/Animator.h"
#include <algorithm>
#include <utility>

Animator::Animator(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Animator::bakeAnimation(const std::string& value) {
    if (value.empty()
        || std::find(animations_.begin(), animations_.end(), value) != animations_.end()) {
        return false;
    }
    animations_.push_back(value);
    return true;
}

bool Animator::validateRig(int amount) {
    if (amount <= 0 || amount != static_cast<int>(animations_.size())) {
        return false;
    }
    rigValid_ = true;
    active_ = true;
    return true;
}

int Animator::animationCount() const noexcept {
    return static_cast<int>(animations_.size());
}

bool Animator::rigValidated() const noexcept {
    return rigValid_;
}

bool Animator::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Animator::getId() const noexcept { return id_; }
const std::string& Animator::getName() const noexcept { return name_; }
bool Animator::isActive() const noexcept { return active_; }
