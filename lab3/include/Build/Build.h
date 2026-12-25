#pragma once

#include <string>

class Build {
public:
    Build(int id = 0, std::string name = "Build");
    bool compileBuild(const std::string& value);
    bool signBuild(int amount);
    bool isCompiled() const noexcept;
    bool isSigned() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool compiled_{false};
    bool signed_{false};
};
