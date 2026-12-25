#pragma once

#include <string>
#include <vector>

class Platform {
public:
    Platform(int id = 0, std::string name = "Platform");
    bool enablePlatform(const std::string& value);
    bool verifyCompatibility(int amount);
    int platformCount() const noexcept;
    bool compatibilityVerified() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> platforms_;
    bool compatibilityVerified_{false};
};
