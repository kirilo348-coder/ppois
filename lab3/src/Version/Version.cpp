#include "Version/Version.h"
#include <utility>
Version::Version(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Version::incrementVersion(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    constexpr int initialVersionNumber = 1;
    ++currentNumber_;
    if (currentNumber_ == 0) currentNumber_ = initialVersionNumber;
    return true;
}
bool Version::compareVersions(int amount) {
    if (amount <= 0 || currentNumber_ <= 0) return false;
    published_ = amount == 1;
    active_ = published_;
    return published_;
}
int Version::currentNumber() const noexcept { return currentNumber_; }
bool Version::versionPublished() const noexcept { return published_; }
bool Version::validate() const { return id_ >= 0 && !name_.empty(); }
int Version::getId() const noexcept { return id_; }
const std::string& Version::getName() const noexcept { return name_; }
bool Version::isActive() const noexcept { return active_; }
