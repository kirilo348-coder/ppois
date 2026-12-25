#include "Dialogue/Dialogue.h"
#include <algorithm>
#include <utility>
Dialogue::Dialogue(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Dialogue::selectBranch(const std::string& value) {
    if (value.empty() || std::find(branches_.begin(), branches_.end(), value) != branches_.end()) return false;
    branches_.push_back(value);
    return true;
}
bool Dialogue::advanceDialogue(int amount) {
    if (amount <= 0 || amount != static_cast<int>(branches_.size())) return false;
    advanced_ = true;
    active_ = true;
    return true;
}
int Dialogue::branchCount() const noexcept { return static_cast<int>(branches_.size()); }
bool Dialogue::dialogueAdvanced() const noexcept { return advanced_; }
bool Dialogue::validate() const { return id_ >= 0 && !name_.empty(); }
int Dialogue::getId() const noexcept { return id_; }
const std::string& Dialogue::getName() const noexcept { return name_; }
bool Dialogue::isActive() const noexcept { return active_; }
