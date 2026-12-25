#pragma once

#include <string>

class Animation {
public:
    Animation(int id = 0, std::string name = "Animation");
    bool blendAnimation(const std::string& value);
    bool validateLoop(int amount);
    bool blendSet() const noexcept;
    bool loopValid() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::string blend_;
    bool loopValid_{false};
};
