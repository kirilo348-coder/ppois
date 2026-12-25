#pragma once

#include <string>
#include <vector>

class Bug {
public:
    Bug(int id = 0, std::string name = "Bug");
    bool reproduceBug(const std::string& value);
    bool closeBug(int amount);
    int openBugCount() const noexcept;
    int closedBugCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> openBugs_;
    int closedBugs_{0};
};
