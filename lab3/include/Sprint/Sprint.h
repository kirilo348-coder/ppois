#pragma once

#include <string>

class Sprint {
public:
    Sprint(int id = 0, std::string name = "Sprint");
    bool startSprint(const std::string& value);
    bool closeSprint(int amount);
    bool isRunning() const noexcept;
    bool isCompleted() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool running_{false};
    bool completed_{false};
};
