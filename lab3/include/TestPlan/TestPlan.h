#pragma once

#include <string>
#include <vector>

class TestPlan {
public:
    TestPlan(int id = 0, std::string name = "TestPlan");
    bool coverRequirement(const std::string& value);
    bool approveTestPlan(int amount);
    int requirementCount() const noexcept;
    bool planApproved() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> requirements_;
    bool approved_{false};
};
