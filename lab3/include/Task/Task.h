#pragma once

#include <string>
#include <vector>

class Task {
public:
    Task(int id = 0, std::string name = "Task");
    bool assignTask(const std::string& value);
    bool completeTask(int amount);
    int taskCount() const noexcept;
    int completedTaskCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> tasks_;
    int completedTasks_{0};
};
