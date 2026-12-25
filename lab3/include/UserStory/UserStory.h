#pragma once

#include <string>
#include <vector>

class UserStory {
public:
    UserStory(int id = 0, std::string name = "UserStory");
    bool refineStory(const std::string& value);
    bool acceptStory(int amount);
    int storyCount() const noexcept;
    bool allAccepted() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> stories_;
    bool accepted_{false};
};
