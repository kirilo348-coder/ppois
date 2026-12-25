#pragma once

#include <string>
#include <vector>

class Asset {
public:
    Asset(int id = 0, std::string name = "Asset");
    bool importAsset(const std::string& value);
    bool packageAsset(int amount);
    int assetCount() const noexcept;
    bool packageReady() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> assets_;
    bool packaged_{false};
};
