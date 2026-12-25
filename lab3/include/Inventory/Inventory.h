#pragma once

#include <string>
#include <unordered_map>

class Inventory {
public:
    Inventory(int id = 0, std::string name = "Inventory");
    bool addItem(const std::string& value);
    bool removeItem(int amount);
    int itemTypes() const noexcept;
    int itemCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::unordered_map<std::string, int> items_;
};
