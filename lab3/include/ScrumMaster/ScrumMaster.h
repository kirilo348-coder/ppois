#pragma once

#include <string>
#include <vector>

class ScrumMaster {
public:
    ScrumMaster(int id = 0, std::string name = "ScrumMaster");
    bool facilitateSprint(const std::string& value);
    bool removeBlocker(int amount);
    int ceremonyCount() const noexcept;
    int blockerCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> ceremonies_;
    int blockers_{0};
};
