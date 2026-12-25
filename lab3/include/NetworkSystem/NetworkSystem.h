#pragma once

#include <string>

class NetworkSystem {
public:
    NetworkSystem(int id = 0, std::string name = "NetworkSystem");
    bool establishSession(const std::string& value);
    bool syncState(int amount);
    bool sessionEstablished() const noexcept;
    int syncedClients() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool sessionEstablished_{false};
    int syncedClients_{0};
};
