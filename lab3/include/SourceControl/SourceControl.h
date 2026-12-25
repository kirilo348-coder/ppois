#pragma once

#include <string>

class SourceControl {
public:
    SourceControl(int id = 0, std::string name = "SourceControl");
    bool commitChanges(const std::string& value);
    bool tagRelease(int amount);
    int commitCount() const noexcept;
    bool releaseTagged() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int commits_{0};
    bool tagged_{false};
};
