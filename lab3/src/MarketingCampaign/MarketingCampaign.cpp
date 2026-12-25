#include "MarketingCampaign/MarketingCampaign.h"
#include <utility>
MarketingCampaign::MarketingCampaign(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool MarketingCampaign::launchCampaign(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    return true;
}
bool MarketingCampaign::measureConversion(int amount) {
    constexpr int maximumConversionCount = 100000000;
    if (amount <= 0 || amount > maximumConversionCount) return false;
    conversions_ = amount;
    reach_ = amount;
    active_ = true;
    return true;
}
int MarketingCampaign::reach() const noexcept { return reach_; }
int MarketingCampaign::conversions() const noexcept { return conversions_; }
bool MarketingCampaign::validate() const { return id_ >= 0 && !name_.empty(); }
int MarketingCampaign::getId() const noexcept { return id_; }
const std::string& MarketingCampaign::getName() const noexcept { return name_; }
bool MarketingCampaign::isActive() const noexcept { return active_; }
