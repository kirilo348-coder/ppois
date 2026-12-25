#include "TestPlan/TestPlan.h"
#include <algorithm>
#include <utility>
TestPlan::TestPlan(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool TestPlan::coverRequirement(const std::string& value) {
    if (value.empty() || std::find(requirements_.begin(), requirements_.end(), value) != requirements_.end()) return false;
    requirements_.push_back(value);
    return true;
}
bool TestPlan::approveTestPlan(int amount) {
    if (amount <= 0 || amount != static_cast<int>(requirements_.size())) return false;
    approved_ = true;
    active_ = true;
    return true;
}
int TestPlan::requirementCount() const noexcept { return static_cast<int>(requirements_.size()); }
bool TestPlan::planApproved() const noexcept { return approved_; }
bool TestPlan::validate() const { return id_ >= 0 && !name_.empty(); }
int TestPlan::getId() const noexcept { return id_; }
const std::string& TestPlan::getName() const noexcept { return name_; }
bool TestPlan::isActive() const noexcept { return active_; }
