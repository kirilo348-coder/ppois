#pragma once

#include <string>
#include <vector>

class QAEngineer {
public:
    QAEngineer(int id = 0, std::string name = "QAEngineer");
    bool inspectBuild(const std::string& value);
    bool fileDefect(int amount);
    int inspectedBuildCount() const noexcept;
    int defectCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int inspectedBuilds_{0};
    std::vector<std::string> defects_;
};
