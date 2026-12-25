#include "Platform/Platform.h"
#include <algorithm>
#include <utility>
Platform::Platform(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Platform::enablePlatform(const std::string& value) {
    if (value.empty() || std::find(platforms_.begin(), platforms_.end(), value) != platforms_.end()) return false;
    platforms_.push_back(value);
    return true;
}
bool Platform::verifyCompatibility(int amount) {
    if (amount <= 0 || amount != static_cast<int>(platforms_.size())) return false;
    compatibilityVerified_ = true;
    active_ = true;
    return true;
}
int Platform::platformCount() const noexcept { return static_cast<int>(platforms_.size()); }
bool Platform::compatibilityVerified() const noexcept { return compatibilityVerified_; }
bool Platform::validate() const { return id_ >= 0 && !name_.empty(); }
int Platform::getId() const noexcept { return id_; }
const std::string& Platform::getName() const noexcept { return name_; }
bool Platform::isActive() const noexcept { return active_; }
