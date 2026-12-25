#pragma once

#include <string>
#include <vector>

class GameProject {
public:
    enum class Genre {
        RolePlaying,
        Platformer,
        Strategy
    };

    GameProject(int id = 0, std::string name = "GameProject");
    bool setGenre(Genre genre);
    Genre getGenre() const noexcept;
    const char* getGenreName() const noexcept;
    bool planMilestones(const std::string& value);
    bool validateProjectScope(int amount);
    std::size_t milestoneCount() const noexcept;
    int getScopePoints() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> milestones_;
    int scopePoints_{0};
    Genre genre_{Genre::RolePlaying};
};
