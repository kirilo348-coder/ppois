#include "Engine/Engine.h"
#include <utility>
Engine::Engine(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Engine::compileEngine(const std::string& value) {
    if (value.empty() || compiled_) return false;
    name_ = value;
    compiled_ = true;
    return true;
}
bool Engine::hotReload(int amount) {
    if (amount != 1 || !compiled_) return false;
    hotReloadEnabled_ = true;
    active_ = true;
    return true;
}
bool Engine::engineCompiled() const noexcept { return compiled_; }
bool Engine::hotReloadAvailable() const noexcept { return hotReloadEnabled_; }
bool Engine::validate() const { return id_ >= 0 && !name_.empty(); }
int Engine::getId() const noexcept { return id_; }
const std::string& Engine::getName() const noexcept { return name_; }
bool Engine::isActive() const noexcept { return active_; }
