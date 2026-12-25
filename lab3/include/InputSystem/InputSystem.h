#pragma once

#include <string>
#include <vector>

class InputSystem {
public:
    InputSystem(int id = 0, std::string name = "InputSystem");
    bool bindControls(const std::string& value);
    bool processInput(int amount);
    int bindingCount() const noexcept;
    bool inputProcessed() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> bindings_;
    bool processed_{false};
};
