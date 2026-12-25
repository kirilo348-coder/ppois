#pragma once

#include <string>
#include <vector>

class Artist {
public:
    Artist(int id = 0, std::string name = "Artist");
    bool produceAsset(const std::string& value);
    bool optimizeTexture(int amount);
    bool removeAsset(const std::string& value);
    std::vector<std::string> getAssets() const;
    int assetCount() const noexcept;
    int textureBudget() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> assets_;
    int textureMemoryMb_{0};
};
