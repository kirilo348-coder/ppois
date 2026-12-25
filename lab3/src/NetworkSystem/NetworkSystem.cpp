#include "NetworkSystem/NetworkSystem.h"
#include <utility>
NetworkSystem::NetworkSystem(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool NetworkSystem::establishSession(const std::string& value) {
    if (value.empty() || sessionEstablished_) return false;
    name_ = value;
    sessionEstablished_ = true;
    return true;
}
bool NetworkSystem::syncState(int amount) {
    constexpr int maximumClients = 1000;
    if (amount <= 0 || amount > maximumClients || !sessionEstablished_) return false;
    syncedClients_ = amount;
    active_ = true;
    return true;
}
bool NetworkSystem::sessionEstablished() const noexcept { return sessionEstablished_; }
int NetworkSystem::syncedClients() const noexcept { return syncedClients_; }
bool NetworkSystem::validate() const { return id_ >= 0 && !name_.empty(); }
int NetworkSystem::getId() const noexcept { return id_; }
const std::string& NetworkSystem::getName() const noexcept { return name_; }
bool NetworkSystem::isActive() const noexcept { return active_; }
