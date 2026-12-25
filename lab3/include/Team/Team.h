#pragma once

#include <string>
#include <vector>

class Team {
public:
    Team(int id = 0, std::string name = "Team");
    bool formSquad(const std::string& value);
    bool balanceRoles(int amount);
    std::size_t roleCount() const noexcept;
    bool hasBalancedRoles() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> roles_;
    bool rolesBalanced_{false};
};
