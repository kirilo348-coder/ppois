#pragma once

#include <string>
#include <vector>

class Quest {
public:
    Quest(int id = 0, std::string name = "Quest");
    bool activateQuest(const std::string& value);
    bool rewardPlayer(int amount);
    int questCount() const noexcept;
    int rewardPoints() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> quests_;
    int rewards_{0};
};
