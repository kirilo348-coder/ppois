#pragma once

#include <string>
#include <vector>

class Animator {
public:
    Animator(int id = 0, std::string name = "Animator");
    bool bakeAnimation(const std::string& value);
    bool validateRig(int amount);
    int animationCount() const noexcept;
    bool rigValidated() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> animations_;
    bool rigValid_{false};
};
