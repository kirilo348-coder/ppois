#include "Artist/Artist.h"
#include <algorithm>
#include <utility>

Artist::Artist(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Artist::produceAsset(const std::string& value) {
    if (value.empty()
        || std::find(assets_.begin(), assets_.end(), value) != assets_.end()) {
        return false;
    }
    assets_.push_back(value);
    return true;
}

bool Artist::optimizeTexture(int amount) {
    constexpr int maximumTextureMemoryMb = 16384;
    if (amount <= 0 || amount > maximumTextureMemoryMb || assets_.empty()) {
        return false;
    }
    textureMemoryMb_ = amount;
    active_ = true;
    return true;
}

int Artist::assetCount() const noexcept {
    return static_cast<int>(assets_.size());
}

int Artist::textureBudget() const noexcept {
    return textureMemoryMb_;
}

bool Artist::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Artist::getId() const noexcept { return id_; }
const std::string& Artist::getName() const noexcept { return name_; }
bool Artist::isActive() const noexcept { return active_; }

bool Artist::removeAsset(const std::string& value) {
    const auto position =
        std::find(assets_.begin(), assets_.end(), value);
    if (position == assets_.end()) {
        return false;
    }
    assets_.erase(position);
    active_ = !assets_.empty();
    return true;
}

std::vector<std::string> Artist::getAssets() const {
    return assets_;
}
