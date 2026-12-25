#pragma once

#include <string>
#include <vector>

class SaveSystem {
public:
    SaveSystem(int id = 0, std::string name = "SaveSystem");
    bool saveProfile(const std::string& value);
    bool restoreProfile(int amount);
    int slotCount() const noexcept;
    bool profileRestored() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> saves_;
    bool restored_{false};
};
