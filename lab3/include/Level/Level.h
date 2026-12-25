#pragma once

#include <string>

class Level {
public:
    Level(int id = 0, std::string name = "Level");
    bool generateLevel(const std::string& value);
    bool validateNavigation(int amount);
    int generatedRooms() const noexcept;
    bool navigationValidated() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int rooms_{0};
    bool navigationValid_{false};
};
