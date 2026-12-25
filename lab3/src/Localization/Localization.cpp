#include "Localization/Localization.h"
#include <utility>
Localization::Localization(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Localization::addTranslation(const std::string& value) {
    if (value.empty()) return false;
    const std::size_t separator = value.find('=');
    if (separator == std::string::npos) {
        translations_[value] = value;
    } else if (separator == 0) {
        return false;
    } else {
        translations_[value.substr(0, separator)] = value.substr(separator + 1);
    }
    return true;
}
bool Localization::verifyStrings(int amount) {
    if (amount <= 0 || amount != static_cast<int>(translations_.size())) return false;
    verified_ = true;
    active_ = true;
    return true;
}
int Localization::languageCount() const noexcept { return static_cast<int>(translations_.size()); }
bool Localization::stringsVerified() const noexcept { return verified_; }
bool Localization::validate() const { return id_ >= 0 && !name_.empty(); }
int Localization::getId() const noexcept { return id_; }
const std::string& Localization::getName() const noexcept { return name_; }
bool Localization::isActive() const noexcept { return active_; }
