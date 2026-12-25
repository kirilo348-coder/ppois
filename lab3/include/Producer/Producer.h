#pragma once

#include <string>
#include <vector>

class Producer {
public:
    Producer(int id = 0, std::string name = "Producer");
    bool prioritizeBacklog(const std::string& value);
    bool trackRelease(int amount);
    int backlogSize() const noexcept;
    bool releaseTracked() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> backlog_;
    bool releaseTracked_{false};
};
