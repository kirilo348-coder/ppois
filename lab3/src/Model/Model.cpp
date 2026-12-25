#include "Model/Model.h"
#include <utility>
Model::Model(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Model::optimizeMesh(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool Model::retopologize(int amount) {
    constexpr int maximumPolygonBudget = 1000000;
    if (amount <= 0 || amount > maximumPolygonBudget) return false;
    polygons_ = amount;
    topologyValid_ = true;
    active_ = true;
    return true;
}
int Model::polygonBudget() const noexcept { return polygons_; }
bool Model::topologyValid() const noexcept { return topologyValid_; }
bool Model::validate() const { return id_ >= 0 && !name_.empty(); }
int Model::getId() const noexcept { return id_; }
const std::string& Model::getName() const noexcept { return name_; }
bool Model::isActive() const noexcept { return active_; }
