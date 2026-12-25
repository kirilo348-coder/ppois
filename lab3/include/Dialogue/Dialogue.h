#pragma once

#include <string>
#include <vector>

class Dialogue {
public:
    Dialogue(int id = 0, std::string name = "Dialogue");
    bool selectBranch(const std::string& value);
    bool advanceDialogue(int amount);
    int branchCount() const noexcept;
    bool dialogueAdvanced() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> branches_;
    bool advanced_{false};
};
