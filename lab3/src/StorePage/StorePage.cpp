#include "StorePage/StorePage.h"
#include <utility>
StorePage::StorePage(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool StorePage::publishMetadata(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    metadataPublished_ = true;
    return true;
}
bool StorePage::scheduleListing(int amount) {
    if (amount != 1 || !metadataPublished_) return false;
    listingScheduled_ = true;
    active_ = true;
    return true;
}
bool StorePage::metadataPublished() const noexcept { return metadataPublished_; }
bool StorePage::listingScheduled() const noexcept { return listingScheduled_; }
bool StorePage::validate() const { return id_ >= 0 && !name_.empty(); }
int StorePage::getId() const noexcept { return id_; }
const std::string& StorePage::getName() const noexcept { return name_; }
bool StorePage::isActive() const noexcept { return active_; }
