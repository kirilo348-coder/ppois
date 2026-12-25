#include "PerformanceTest/PerformanceTest.h"
#include <utility>
PerformanceTest::PerformanceTest(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool PerformanceTest::measureFPS(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool PerformanceTest::findBottleneck(int amount) {
    constexpr int minimumPlayFps = 1;
    constexpr int maximumMeasuredFps = 1000;
    if (amount < minimumPlayFps || amount > maximumMeasuredFps) return false;
    fps_ = amount;
    bottleneckFound_ = true;
    active_ = true;
    return true;
}
int PerformanceTest::measuredFps() const noexcept { return fps_; }
bool PerformanceTest::bottleneckFound() const noexcept { return bottleneckFound_; }
bool PerformanceTest::validate() const { return id_ >= 0 && !name_.empty(); }
int PerformanceTest::getId() const noexcept { return id_; }
const std::string& PerformanceTest::getName() const noexcept { return name_; }
bool PerformanceTest::isActive() const noexcept { return active_; }
