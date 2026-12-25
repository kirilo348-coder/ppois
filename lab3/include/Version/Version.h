#pragma once

#include <string>

class Version {
public:
    Version(int id = 0, std::string name = "Version");
    bool incrementVersion(const std::string& value);
    bool compareVersions(int amount);
    int currentNumber() const noexcept;
    bool versionPublished() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int currentNumber_{0};
    bool published_{false};
};
