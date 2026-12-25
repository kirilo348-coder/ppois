#pragma once
#include <string>
#include <vector>

class Developer {
public:
    Developer(int id = 0, std::string name = "Developer");
    bool estimateTask(const std::string& value);
    bool submitImplementation(int amount);
    bool estimateCompleteness() const noexcept;
    int taskCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> tasks_;
    int implementedTasks_{0};
};
