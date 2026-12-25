#include "Build/Build.h"

#include <utility>

Build::Build(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Build::compileBuild(const std::string& value) {
    if (value.empty() || compiled_) {
        return false;
    }
    name_ = value;
    compiled_ = true;
    return true;
}

bool Build::signBuild(int amount) {
    if (!compiled_ || signed_ || amount != 1) {
        return false;
    }
    signed_ = true;
    active_ = true;
    return true;
}

bool Build::isCompiled() const noexcept {
    return compiled_;
}

bool Build::isSigned() const noexcept {
    return signed_;
}

bool Build::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Build::getId() const noexcept {
    return id_;
}

const std::string& Build::getName() const noexcept {
    return name_;
}

bool Build::isActive() const noexcept {
    return active_;
}
