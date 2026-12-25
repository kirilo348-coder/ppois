#pragma once

#include <string>
#include <unordered_map>

class Localization {
public:
    Localization(int id = 0, std::string name = "Localization");
    bool addTranslation(const std::string& value);
    bool verifyStrings(int amount);
    int languageCount() const noexcept;
    bool stringsVerified() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::unordered_map<std::string, std::string> translations_;
    bool verified_{false};
};
