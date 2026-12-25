#pragma once

#include <string>

class Model {
public:
    Model(int id = 0, std::string name = "Model");
    bool optimizeMesh(const std::string& value);
    bool retopologize(int amount);
    int polygonBudget() const noexcept;
    bool topologyValid() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int polygons_{0};
    bool topologyValid_{false};
};
