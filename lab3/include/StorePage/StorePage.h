#pragma once

#include <string>

class StorePage {
public:
    StorePage(int id = 0, std::string name = "StorePage");
    bool publishMetadata(const std::string& value);
    bool scheduleListing(int amount);
    bool metadataPublished() const noexcept;
    bool listingScheduled() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool metadataPublished_{false};
    bool listingScheduled_{false};
};
