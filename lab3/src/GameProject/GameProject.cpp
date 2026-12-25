#include "GameProject/GameProject.h"

#include <algorithm>
#include <utility>

GameProject::GameProject(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool GameProject::setGenre(Genre genre) {
    switch (genre) {
        case Genre::RolePlaying:
        case Genre::Platformer:
        case Genre::Strategy:
            break;
        default:
            return false;
    }
    genre_ = genre;
    active_ = true;
    return true;
}

GameProject::Genre GameProject::getGenre() const noexcept {
    return genre_;
}

const char* GameProject::getGenreName() const noexcept {
    switch (genre_) {
        case Genre::RolePlaying:
            return "Ролевая игра";
        case Genre::Platformer:
            return "Платформер";
        case Genre::Strategy:
            return "Стратегия";
    }
    return "Не выбран";
}

bool GameProject::planMilestones(const std::string& value) {
    if (value.empty()) {
        return false;
    }
    if (std::find(milestones_.begin(), milestones_.end(), value)
        != milestones_.end()) {
        return true;
    }
    milestones_.push_back(value);
    return true;
}

bool GameProject::validateProjectScope(int amount) {
    constexpr int maximumScopePoints = 100;
    if (milestones_.empty() || amount <= 0
        || amount > maximumScopePoints) {
        return false;
    }
    scopePoints_ = amount;
    active_ = true;
    return true;
}

std::size_t GameProject::milestoneCount() const noexcept {
    return milestones_.size();
}

int GameProject::getScopePoints() const noexcept {
    return scopePoints_;
}

bool GameProject::validate() const {
    return id_ >= 0 && !name_.empty();
}

int GameProject::getId() const noexcept {
    return id_;
}

const std::string& GameProject::getName() const noexcept {
    return name_;
}

bool GameProject::isActive() const noexcept {
    return active_;
}
