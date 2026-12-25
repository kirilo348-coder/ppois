#pragma once

#include <string>

class GameScene {
public:
    GameScene(int id = 0, std::string name = "GameScene");
    bool loadScene(const std::string& value);
    bool unloadScene(int amount);
    bool sceneLoaded() const noexcept;
    bool sceneUnloaded() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool loaded_{false};
    bool unloaded_{false};
};
