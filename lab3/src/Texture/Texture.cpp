#include "Texture/Texture.h"
#include <utility>
Texture::Texture(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Texture::compressTexture(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool Texture::checkResolution(int amount) {
    constexpr int maximumTextureSize = 16384;
    if (amount <= 0 || amount > maximumTextureSize) return false;
    size_ = amount;
    resolutionValid_ = true;
    active_ = true;
    return true;
}
int Texture::textureSize() const noexcept { return size_; }
bool Texture::resolutionValid() const noexcept { return resolutionValid_; }
bool Texture::validate() const { return id_ >= 0 && !name_.empty(); }
int Texture::getId() const noexcept { return id_; }
const std::string& Texture::getName() const noexcept { return name_; }
bool Texture::isActive() const noexcept { return active_; }
