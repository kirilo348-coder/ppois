#pragma once

#include <string>

class Engine {
public:
    Engine(int id = 0, std::string name = "Engine");
    bool compileEngine(const std::string& value);
    bool hotReload(int amount);
    bool engineCompiled() const noexcept;
    bool hotReloadAvailable() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool compiled_{false};
    bool hotReloadEnabled_{false};
};
