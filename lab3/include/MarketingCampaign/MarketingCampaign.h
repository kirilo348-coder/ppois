#pragma once

#include <string>

class MarketingCampaign {
public:
    MarketingCampaign(int id = 0, std::string name = "MarketingCampaign");
    bool launchCampaign(const std::string& value);
    bool measureConversion(int amount);
    int reach() const noexcept;
    int conversions() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    int reach_{0};
    int conversions_{0};
};
