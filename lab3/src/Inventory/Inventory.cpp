#include "Inventory/Inventory.h"
#include <utility>
Inventory::Inventory(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Inventory::addItem(const std::string& value) {
    if (value.empty()) return false;
    ++items_[value];
    active_ = true;
    return true;
}
bool Inventory::removeItem(int amount) {
    if (amount <= 0 || items_.empty()) return false;
    for (auto& item : items_) {
        if (item.second <= 0) continue;
        item.second -= amount;
        if (item.second < 0) item.second = 0;
        break;
    }
    return true;
}
int Inventory::itemTypes() const noexcept { return static_cast<int>(items_.size()); }
int Inventory::itemCount() const noexcept {
    int count = 0;
    for (const auto& item : items_) count += item.second;
    return count;
}
bool Inventory::validate() const { return id_ >= 0 && !name_.empty(); }
int Inventory::getId() const noexcept { return id_; }
const std::string& Inventory::getName() const noexcept { return name_; }
bool Inventory::isActive() const noexcept { return active_; }
