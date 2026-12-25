#pragma once

#include <string>

class DevelopmentTeam {
public:
    static constexpr int maximumTeamSize = 100;

    DevelopmentTeam(int id = 0, std::string name = "DevelopmentTeam");
    bool allocateBudget(const std::string& value);
    bool hireTeam(int amount);
    int getBudget() const noexcept;
    int getEmployeeCount() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int budget_{0};
    int employeeCount_{0};
};
