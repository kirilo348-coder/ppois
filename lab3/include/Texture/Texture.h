#pragma once

#include <string>

class Texture {
public:
    Texture(int id = 0, std::string name = "Texture");
    bool compressTexture(const std::string& value);
    bool checkResolution(int amount);
    int textureSize() const noexcept;
    bool resolutionValid() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int size_{0};
    bool resolutionValid_{false};
};
