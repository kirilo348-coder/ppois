#include "DevelopmentTeam/DevelopmentTeam.h"

#include <charconv>
#include <utility>

DevelopmentTeam::DevelopmentTeam(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool DevelopmentTeam::allocateBudget(const std::string& value) {
    int parsedBudget = 0;
    const auto result = std::from_chars(
        value.data(),
        value.data() + value.size(),
        parsedBudget
    );
    if (value.empty() || result.ec != std::errc{}
        || result.ptr != value.data() + value.size()
        || parsedBudget <= 0) {
        return false;
    }
    budget_ = parsedBudget;
    return true;
}

bool DevelopmentTeam::hireTeam(int amount) {
    if (budget_ <= 0 || amount <= 0 || amount > maximumTeamSize) {
        return false;
    }
    employeeCount_ = amount;
    active_ = true;
    return true;
}

int DevelopmentTeam::getBudget() const noexcept {
    return budget_;
}

int DevelopmentTeam::getEmployeeCount() const noexcept {
    return employeeCount_;
}

bool DevelopmentTeam::validate() const {
    return id_ >= 0 && !name_.empty();
}

int DevelopmentTeam::getId() const noexcept {
    return id_;
}

const std::string& DevelopmentTeam::getName() const noexcept {
    return name_;
}

bool DevelopmentTeam::isActive() const noexcept {
    return active_;
}
