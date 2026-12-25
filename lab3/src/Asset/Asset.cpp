#include "Asset/Asset.h"
#include <algorithm>
#include <utility>
Asset::Asset(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Asset::importAsset(const std::string& value) {
    if (value.empty() || std::find(assets_.begin(), assets_.end(), value) != assets_.end()) return false;
    assets_.push_back(value);
    return true;
}
bool Asset::packageAsset(int amount) {
    if (amount != 1 || assets_.empty()) return false;
    packaged_ = true;
    active_ = true;
    return true;
}
int Asset::assetCount() const noexcept { return static_cast<int>(assets_.size()); }
bool Asset::packageReady() const noexcept { return packaged_; }
bool Asset::validate() const { return id_ >= 0 && !name_.empty(); }
int Asset::getId() const noexcept { return id_; }
const std::string& Asset::getName() const noexcept { return name_; }
bool Asset::isActive() const noexcept { return active_; }
