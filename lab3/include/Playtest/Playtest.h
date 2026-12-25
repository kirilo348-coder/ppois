#pragma once

#include <string>
#include <vector>

class Playtest {
public:
    Playtest(int id = 0, std::string name = "Playtest");
    bool invitePlayers(const std::string& value);
    bool collectFeedback(int amount);
    int testerCount() const noexcept;
    int feedbackCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> testers_;
    int feedback_{0};
};
