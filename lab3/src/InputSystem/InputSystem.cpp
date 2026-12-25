#include "InputSystem/InputSystem.h"
#include <algorithm>
#include <utility>
InputSystem::InputSystem(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool InputSystem::bindControls(const std::string& value) {
    if (value.empty() || std::find(bindings_.begin(), bindings_.end(), value) != bindings_.end()) return false;
    bindings_.push_back(value);
    return true;
}
bool InputSystem::processInput(int amount) {
    if (amount != 1 || bindings_.empty()) return false;
    processed_ = true;
    active_ = true;
    return true;
}
int InputSystem::bindingCount() const noexcept { return static_cast<int>(bindings_.size()); }
bool InputSystem::inputProcessed() const noexcept { return processed_; }
bool InputSystem::validate() const { return id_ >= 0 && !name_.empty(); }
int InputSystem::getId() const noexcept { return id_; }
const std::string& InputSystem::getName() const noexcept { return name_; }
bool InputSystem::isActive() const noexcept { return active_; }
