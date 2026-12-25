#pragma once

#include <string>
#include <vector>

class Designer {
public:
    Designer(int id = 0, std::string name = "Designer");
    bool createConcept(const std::string& value);
    bool approveLayout(int amount);
    int conceptCount() const noexcept;
    bool layoutApproved() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> concepts_;
    bool approved_{false};
};
