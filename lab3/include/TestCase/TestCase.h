#pragma once

#include <string>

class TestCase {
public:
    TestCase(int id = 0, std::string name = "TestCase");
    bool executeTest(const std::string& value);
    bool recordResult(int amount);
    int executedTests() const noexcept;
    int failedTests() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int executed_{0};
    int failed_{0};
};
