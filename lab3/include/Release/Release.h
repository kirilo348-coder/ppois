#pragma once

#include <string>

class Release {
public:
    Release(int id = 0, std::string name = "Release");
    bool prepareRelease(const std::string& value);
    bool deployRelease(int amount);
    bool isPrepared() const noexcept;
    bool isDeployed() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool prepared_{false};
    bool deployed_{false};
};
