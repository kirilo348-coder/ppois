#include "QAEngineer/QAEngineer.h"
#include <algorithm>
#include <utility>
QAEngineer::QAEngineer(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool QAEngineer::inspectBuild(const std::string& value) {
    if (value.empty()) return false;
    ++inspectedBuilds_;
    name_ = value;
    return true;
}
bool QAEngineer::fileDefect(int amount) {
    if (amount < 0) return false;
    defects_.push_back("Defect " + std::to_string(static_cast<int>(defects_.size()) + amount));
    active_ = inspectedBuilds_ > 0;
    return true;
}
int QAEngineer::inspectedBuildCount() const noexcept { return inspectedBuilds_; }
int QAEngineer::defectCount() const noexcept { return static_cast<int>(defects_.size()); }
bool QAEngineer::validate() const { return id_ >= 0 && !name_.empty(); }
int QAEngineer::getId() const noexcept { return id_; }
const std::string& QAEngineer::getName() const noexcept { return name_; }
bool QAEngineer::isActive() const noexcept { return active_; }
