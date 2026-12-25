#include "Level/Level.h"
#include <utility>
Level::Level(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Level::generateLevel(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool Level::validateNavigation(int amount) {
    constexpr int minimumRooms = 1;
    constexpr int maximumRooms = 1000;
    if (amount < minimumRooms || amount > maximumRooms) return false;
    rooms_ = amount;
    navigationValid_ = true;
    active_ = true;
    return true;
}
int Level::generatedRooms() const noexcept { return rooms_; }
bool Level::navigationValidated() const noexcept { return navigationValid_; }
bool Level::validate() const { return id_ >= 0 && !name_.empty(); }
int Level::getId() const noexcept { return id_; }
const std::string& Level::getName() const noexcept { return name_; }
bool Level::isActive() const noexcept { return active_; }
