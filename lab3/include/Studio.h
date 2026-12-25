#pragma once

#include "GameProject/GameProject.h"
#include "DevelopmentTeam/DevelopmentTeam.h"
#include "Team/Team.h"
#include "Build/Build.h"
#include "Release/Release.h"
#include "DevelopmentWorkflow.h"

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>


struct ProjectOverview {
    int id;
    std::string name;
    std::string genreName;
    std::string teamName;
    int teamBudget;
    int teamSize;
    std::size_t milestoneCount;
    int scopePoints;
    std::string buildVersion;
    int assetCount;
    int textureBudget;
    int dialogueCount;
    bool narrativeReviewed;
    bool productionPrepared;
    bool contentPrepared;
    bool systemsPrepared;
    bool qualityPrepared;
    bool hasTeam;
    bool hasDevelopment;
    bool hasBuild;
    bool isReleased;
};

class Studio {
public:
    Studio();

    bool createProject(const std::string& name);
    bool createProject(const std::string& name, GameProject::Genre genre);
    bool assignTeam(
        int projectId,
        int teamId,
        const std::string& teamName,
        int budget,
        const std::vector<std::string>& roles
    );
    bool runDevelopmentPipeline(int projectId);
    bool addBuild(int projectId, const std::string& version);
    bool publishRelease(int projectId);
    bool addProjectAsset(
        int projectId,
        const std::string& assetName,
        int textureBudgetMb
    );
    bool addProjectDialogue(int projectId, const std::string& dialogueLine);
    bool reviewProjectNarrative(int projectId);
    bool prepareProjectProduction(int projectId);
    bool prepareProjectContent(int projectId);
    bool configureProjectSystems(int projectId);
    bool prepareProjectQuality(int projectId);
    bool removeProjectAsset(int projectId, const std::string& assetName);
    bool setProjectTextureBudget(int projectId, int textureBudgetMb);
    bool runProjectProductionManagement(int projectId);
    bool runProjectContentManagement(int projectId);
    bool runProjectSystemsManagement(int projectId);
    bool runProjectQualityManagement(int projectId);
    bool addDeveloperTask(int projectId, const std::string& title);
    bool completeDeveloperTasks(int projectId);
    bool startAndCloseSprint(int projectId);
    bool addDesignConcept(int projectId, const std::string& name);
    bool approveDesignLayout(int projectId);
    bool addAnimation(int projectId, const std::string& name);
    bool configureEngine(int projectId);
    bool configureRenderer(int projectId);
    bool configurePhysics(int projectId, int collisionCount);
    bool configureAudio(int projectId, const std::string& trackName, int mixLevel);
    bool configureInput(int projectId, const std::string& binding);
    bool configureSaveSlot(int projectId, const std::string& slotName);
    bool configureLocalization(int projectId, const std::string& language);
    bool configureNetwork(int projectId, int clientCount);
    bool addTestRequirement(int projectId, const std::string& requirement);
    bool runTestCase(int projectId, const std::string& testName);
    bool inspectBuild(int projectId, const std::string& buildName);
    bool runPlaytest(int projectId, const std::string& testerName);
    bool measurePerformance(int projectId, int fps);
    bool enablePlatform(int projectId, const std::string& platformName);
    bool publishStorePage(int projectId, const std::string& title);
    bool removeProjectDialogue(
        int projectId,
        const std::string& dialogueLine
    );
    std::vector<std::string> getProjectAssets(int projectId) const;
    std::vector<std::string> getProjectDialogues(int projectId) const;
    std::size_t projectCount() const noexcept;
    std::vector<ProjectOverview> getProjectOverviews() const;
    std::size_t releasedProjectCount() const noexcept;

private:
    std::vector<std::shared_ptr<GameProject>> projects_;
    std::unordered_map<int, std::shared_ptr<Team>> projectTeams_;
    std::unordered_map<int, std::shared_ptr<DevelopmentTeam>>
        projectDevelopmentTeams_;
    std::unordered_map<int, std::shared_ptr<DevelopmentWorkflow>>
        projectWorkflows_;
    std::unordered_map<int, std::shared_ptr<Build>> projectBuilds_;
    std::unordered_map<int, std::shared_ptr<Release>> projectReleases_;

    bool projectExists(int projectId) const noexcept;
};
