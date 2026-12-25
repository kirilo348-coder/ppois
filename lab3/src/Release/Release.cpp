#include "Release/Release.h"

#include <utility>

Release::Release(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Release::prepareRelease(const std::string& value) {
    if (value.empty() || prepared_) {
        return false;
    }
    name_ = value;
    prepared_ = true;
    return true;
}

bool Release::deployRelease(int amount) {
    if (!prepared_ || deployed_ || amount != 1) {
        return false;
    }
    deployed_ = true;
    active_ = true;
    return true;
}

bool Release::isPrepared() const noexcept {
    return prepared_;
}

bool Release::isDeployed() const noexcept {
    return deployed_;
}

bool Release::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Release::getId() const noexcept {
    return id_;
}

const std::string& Release::getName() const noexcept {
    return name_;
}

bool Release::isActive() const noexcept {
    return active_;
}
