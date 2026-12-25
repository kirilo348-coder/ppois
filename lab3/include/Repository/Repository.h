#pragma once

#include <string>
#include <vector>

class Repository {
public:
    Repository(int id = 0, std::string name = "Repository");
    bool createBranch(const std::string& value);
    bool mergeChanges(int amount);
    int branchCount() const noexcept;
    int mergeCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> branches_;
    int mergeCount_{0};
};
