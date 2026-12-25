#pragma once

#include <string>

class PerformanceTest {
public:
    PerformanceTest(int id = 0, std::string name = "PerformanceTest");
    bool measureFPS(const std::string& value);
    bool findBottleneck(int amount);
    int measuredFps() const noexcept;
    bool bottleneckFound() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int fps_{0};
    bool bottleneckFound_{false};
};
