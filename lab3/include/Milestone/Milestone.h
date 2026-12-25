#pragma once

#include <string>

class Milestone {
public:
    Milestone(int id = 0, std::string name = "Milestone");
    bool setDeadline(const std::string& value);
    bool checkMilestone(int amount);
    bool deadlineSet() const noexcept;
    bool milestoneChecked() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::string deadline_;
    bool checked_{false};
};
