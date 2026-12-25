#include "ScrumMaster/ScrumMaster.h"
#include <algorithm>
#include <utility>
ScrumMaster::ScrumMaster(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool ScrumMaster::facilitateSprint(const std::string& value) {
    if (value.empty() || std::find(ceremonies_.begin(), ceremonies_.end(), value) != ceremonies_.end()) return false;
    ceremonies_.push_back(value);
    blockers_ = 1;
    return true;
}
bool ScrumMaster::removeBlocker(int amount) {
    if (amount < 0 || amount > blockers_) return false;
    blockers_ -= amount;
    active_ = !ceremonies_.empty();
    return true;
}
int ScrumMaster::ceremonyCount() const noexcept { return static_cast<int>(ceremonies_.size()); }
int ScrumMaster::blockerCount() const noexcept { return blockers_; }
bool ScrumMaster::validate() const { return id_ >= 0 && !name_.empty(); }
int ScrumMaster::getId() const noexcept { return id_; }
const std::string& ScrumMaster::getName() const noexcept { return name_; }
bool ScrumMaster::isActive() const noexcept { return active_; }
