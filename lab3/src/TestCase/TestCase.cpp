#include "TestCase/TestCase.h"
#include <utility>
TestCase::TestCase(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool TestCase::executeTest(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    ++executed_;
    return true;
}
bool TestCase::recordResult(int amount) {
    if (amount < 0 || executed_ == 0) return false;
    if (amount > executed_) return false;
    failed_ = amount;
    active_ = failed_ == 0;
    return true;
}
int TestCase::executedTests() const noexcept { return executed_; }
int TestCase::failedTests() const noexcept { return failed_; }
bool TestCase::validate() const { return id_ >= 0 && !name_.empty(); }
int TestCase::getId() const noexcept { return id_; }
const std::string& TestCase::getName() const noexcept { return name_; }
bool TestCase::isActive() const noexcept { return active_; }
