#include "Designer/Designer.h"

#include <algorithm>
#include <utility>

Designer::Designer(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Designer::createConcept(const std::string& value) {
    if (value.empty()
        || std::find(concepts_.begin(), concepts_.end(), value) != concepts_.end()) {
        return false;
    }
    concepts_.push_back(value);
    return true;
}

bool Designer::approveLayout(int amount) {
    if (amount <= 0 || amount != static_cast<int>(concepts_.size())) {
        return false;
    }
    approved_ = true;
    active_ = true;
    return true;
}

int Designer::conceptCount() const noexcept {
    return static_cast<int>(concepts_.size());
}

bool Designer::layoutApproved() const noexcept {
    return approved_;
}

bool Designer::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Designer::getId() const noexcept {
    return id_;
}

const std::string& Designer::getName() const noexcept {
    return name_;
}

bool Designer::isActive() const noexcept {
    return active_;
}
