#pragma once

#include <string>
#include <vector>

class Writer {
public:
    Writer(int id = 0, std::string name = "Writer");
    bool writeDialogue(const std::string& value);
    bool reviewNarrative(int amount);
    bool removeDialogueLine(const std::string& value);
    std::vector<std::string> getDialogueLines() const;
    int dialogueCount() const noexcept;
    bool narrativeReviewed() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> dialogueLines_;
    bool reviewed_{false};
};
