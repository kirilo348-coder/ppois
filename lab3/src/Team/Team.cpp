#include "Team/Team.h"

#include <algorithm>
#include <utility>

Team::Team(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Team::formSquad(const std::string& value) {
    if (value.empty()) {
        return false;
    }
    if (std::find(roles_.begin(), roles_.end(), value) != roles_.end()) {
        return false;
    }
    roles_.push_back(value);
    return true;
}

bool Team::balanceRoles(int amount) {
    if (amount <= 0 || amount > static_cast<int>(roles_.size())) {
        return false;
    }
    rolesBalanced_ = amount == static_cast<int>(roles_.size());
    active_ = rolesBalanced_;
    return rolesBalanced_;
}

std::size_t Team::roleCount() const noexcept {
    return roles_.size();
}

bool Team::hasBalancedRoles() const noexcept {
    return rolesBalanced_;
}

bool Team::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Team::getId() const noexcept {
    return id_;
}

const std::string& Team::getName() const noexcept {
    return name_;
}

bool Team::isActive() const noexcept {
    return active_;
}
