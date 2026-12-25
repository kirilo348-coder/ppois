#include "Writer/Writer.h"
#include <algorithm>
#include <utility>

Writer::Writer(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

bool Writer::writeDialogue(const std::string& value) {
    if (value.empty()
        || std::find(dialogueLines_.begin(), dialogueLines_.end(), value)
            != dialogueLines_.end()) {
        return false;
    }
    dialogueLines_.push_back(value);
    return true;
}

bool Writer::reviewNarrative(int amount) {
    if (amount <= 0 || amount != static_cast<int>(dialogueLines_.size())) {
        return false;
    }
    reviewed_ = true;
    active_ = true;
    return true;
}

int Writer::dialogueCount() const noexcept {
    return static_cast<int>(dialogueLines_.size());
}

bool Writer::narrativeReviewed() const noexcept {
    return reviewed_;
}

bool Writer::validate() const {
    return id_ >= 0 && !name_.empty();
}

int Writer::getId() const noexcept { return id_; }
const std::string& Writer::getName() const noexcept { return name_; }
bool Writer::isActive() const noexcept { return active_; }

bool Writer::removeDialogueLine(const std::string& value) {
    const auto position = std::find(
        dialogueLines_.begin(),
        dialogueLines_.end(),
        value
    );
    if (position == dialogueLines_.end()) {
        return false;
    }
    dialogueLines_.erase(position);
    reviewed_ = false;
    active_ = !dialogueLines_.empty();
    return true;
}

std::vector<std::string> Writer::getDialogueLines() const {
    return dialogueLines_;
}
