#include "Studio.h"
#include "DevelopmentWorkflow.h"

#include <string>
#include <utility>

Studio::Studio() = default;

bool Studio::createProject(const std::string& name) {
    return createProject(name, GameProject::Genre::RolePlaying);
}

bool Studio::createProject(
    const std::string& name,
    GameProject::Genre genre
) {
    if (name.empty()) {
        return false;
    }
    auto project = std::make_shared<GameProject>(
        static_cast<int>(projects_.size() + 1),
        name
    );
    if (!project->setGenre(genre)) {
        return false;
    }
    projects_.push_back(std::move(project));
    return true;
}

bool Studio::assignTeam(
    int projectId,
    int teamId,
    const std::string& teamName,
    int budget,
    const std::vector<std::string>& roles
) {
    if (!projectExists(projectId) || teamId <= 0 || teamName.empty()
        || budget <= 0 || roles.empty()
        || roles.size() > static_cast<std::size_t>(
            DevelopmentTeam::maximumTeamSize
        )) {
        return false;
    }
    if (projectTeams_.find(projectId) != projectTeams_.end()) {
        return false;
    }

    auto developmentTeam = std::make_shared<DevelopmentTeam>(
        teamId,
        teamName
    );
    if (!developmentTeam->allocateBudget(std::to_string(budget))
        || !developmentTeam->hireTeam(static_cast<int>(roles.size()))) {
        return false;
    }

    auto team = std::make_shared<Team>(teamId, teamName);
    for (const auto& role : roles) {
        if (!team->formSquad(role)) {
            return false;
        }
    }
    if (!team->balanceRoles(static_cast<int>(roles.size()))) {
        return false;
    }
    projectTeams_.emplace(projectId, std::move(team));
    projectDevelopmentTeams_.emplace(
        projectId,
        std::move(developmentTeam)
    );
    return true;
}

bool Studio::addBuild(int projectId, const std::string& version) {
    if (!projectExists(projectId) || version.empty()
        || projectTeams_.find(projectId) == projectTeams_.end()
        || projectWorkflows_.find(projectId) == projectWorkflows_.end()
        || projectBuilds_.find(projectId) != projectBuilds_.end()) {
        return false;
    }
    const auto& workflow = projectWorkflows_.at(projectId);
    if (!workflow->productionPrepared()
        || !workflow->contentPrepared()
        || !workflow->systemsPrepared()
        || !workflow->qualityPrepared()) {
        return false;
    }
    auto build = std::make_shared<Build>(projectId, "Build");
    constexpr int signedStatus = 1;
    if (!build->compileBuild(version)
        || !build->signBuild(signedStatus)) {
        return false;
    }
    projectBuilds_[projectId] = std::move(build);
    return true;
}

bool Studio::runDevelopmentPipeline(int projectId) {
    if (!projectExists(projectId)
        || projectTeams_.find(projectId) == projectTeams_.end()
        || projectWorkflows_.find(projectId) != projectWorkflows_.end()) {
        return false;
    }

    auto workflow = std::make_shared<DevelopmentWorkflow>(
        *projects_[static_cast<std::size_t>(projectId - 1)],
        *projectDevelopmentTeams_.at(projectId),
        *projectTeams_.at(projectId)
    );
    if (!workflow->execute()) {
        return false;
    }
    projectWorkflows_.emplace(projectId, std::move(workflow));
    return true;
}

bool Studio::publishRelease(int projectId) {
    const auto build = projectBuilds_.find(projectId);
    if (!projectExists(projectId) || build == projectBuilds_.end()
        || projectWorkflows_.find(projectId) == projectWorkflows_.end()
        || projectReleases_.find(projectId) != projectReleases_.end()) {
        return false;
    }
    auto release = std::make_shared<Release>(
        projectId,
        projects_[static_cast<std::size_t>(projectId - 1)]->getName()
    );
    const auto& buildVersion = build->second->getName();
    constexpr int deployedStatus = 1;
    if (!release->prepareRelease(
            projects_[static_cast<std::size_t>(projectId - 1)]->getName()
                + " version " + buildVersion
        )
        || !release->deployRelease(deployedStatus)) {
        return false;
    }
    projectReleases_.emplace(projectId, std::move(release));
    return true;
}

bool Studio::addProjectAsset(
    int projectId,
    const std::string& assetName,
    int textureBudgetMb
) {
    const auto workflow = projectWorkflows_.find(projectId);
    if (workflow == projectWorkflows_.end()) {
        return false;
    }
    return workflow->second->addAsset(assetName, textureBudgetMb);
}

bool Studio::addProjectDialogue(
    int projectId,
    const std::string& dialogueLine
) {
    const auto workflow = projectWorkflows_.find(projectId);
    if (workflow == projectWorkflows_.end()) {
        return false;
    }
    return workflow->second->addDialogueLine(dialogueLine);
}

bool Studio::reviewProjectNarrative(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    if (workflow == projectWorkflows_.end()) {
        return false;
    }
    return workflow->second->reviewNarrative();
}

bool Studio::runProjectProductionManagement(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->prepareProduction();
}

bool Studio::runProjectContentManagement(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->prepareContent();
}

bool Studio::runProjectSystemsManagement(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureSystems();
}

bool Studio::runProjectQualityManagement(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->completeQualityAndReleasePreparation();
}

bool Studio::addDeveloperTask(int projectId, const std::string& title) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->addDeveloperTask(title);
}

bool Studio::completeDeveloperTasks(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->completeDeveloperTasks();
}

bool Studio::startAndCloseSprint(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->startAndCloseSprint();
}

bool Studio::addDesignConcept(int projectId, const std::string& name) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->addDesignConcept(name);
}

bool Studio::approveDesignLayout(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->approveDesignLayout();
}

bool Studio::addAnimation(int projectId, const std::string& name) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->addAnimation(name);
}

bool Studio::configureEngine(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureEngine();
}

bool Studio::configureRenderer(int projectId) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureRenderer();
}

bool Studio::configurePhysics(int projectId, int collisionCount) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configurePhysics(collisionCount);
}

bool Studio::configureAudio(
    int projectId,
    const std::string& trackName,
    int mixLevel
) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureAudio(trackName, mixLevel);
}

bool Studio::configureInput(int projectId, const std::string& binding) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureInput(binding);
}

bool Studio::configureSaveSlot(int projectId, const std::string& slotName) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureSaveSlot(slotName);
}

bool Studio::configureLocalization(int projectId, const std::string& language) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureLocalization(language);
}

bool Studio::configureNetwork(int projectId, int clientCount) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->configureNetwork(clientCount);
}

bool Studio::addTestRequirement(
    int projectId,
    const std::string& requirement
) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->addTestRequirement(requirement);
}

bool Studio::runTestCase(int projectId, const std::string& testName) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->runTestCase(testName);
}

bool Studio::inspectBuild(int projectId, const std::string& buildName) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->inspectBuild(buildName);
}

bool Studio::runPlaytest(int projectId, const std::string& testerName) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->runPlaytest(testerName);
}

bool Studio::measurePerformance(int projectId, int fps) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->measurePerformance(fps);
}

bool Studio::enablePlatform(int projectId, const std::string& platformName) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->enablePlatform(platformName);
}

bool Studio::publishStorePage(int projectId, const std::string& title) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->publishStorePage(title);
}

bool Studio::removeProjectAsset(
    int projectId,
    const std::string& assetName
) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->removeAsset(assetName);
}

bool Studio::setProjectTextureBudget(
    int projectId,
    int textureBudgetMb
) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->setTextureBudget(textureBudgetMb);
}

bool Studio::removeProjectDialogue(
    int projectId,
    const std::string& dialogueLine
) {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow != projectWorkflows_.end()
        && workflow->second->removeDialogueLine(dialogueLine);
}

std::vector<std::string> Studio::getProjectAssets(
    int projectId
) const {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow == projectWorkflows_.end()
        ? std::vector<std::string>{}
        : workflow->second->getAssets();
}

std::vector<std::string> Studio::getProjectDialogues(
    int projectId
) const {
    const auto workflow = projectWorkflows_.find(projectId);
    return workflow == projectWorkflows_.end()
        ? std::vector<std::string>{}
        : workflow->second->getDialogueLines();
}

std::size_t Studio::projectCount() const noexcept {
    return projects_.size();
}

std::size_t Studio::releasedProjectCount() const noexcept {
    return projectReleases_.size();
}

std::vector<ProjectOverview> Studio::getProjectOverviews() const {
    std::vector<ProjectOverview> overviews;
    overviews.reserve(projects_.size());

    for (const auto& project : projects_) {
        const int projectId = project->getId();
        const auto team = projectTeams_.find(projectId);
        const auto developmentTeam =
            projectDevelopmentTeams_.find(projectId);
        const auto workflow = projectWorkflows_.find(projectId);
        const auto build = projectBuilds_.find(projectId);

        ProjectOverview overview{
            projectId,
            project->getName(),
            project->getGenreName(),
            team == projectTeams_.end() ? "" : team->second->getName(),
            developmentTeam == projectDevelopmentTeams_.end()
                ? 0
                : developmentTeam->second->getBudget(),
            developmentTeam == projectDevelopmentTeams_.end()
                ? 0
                : developmentTeam->second->getEmployeeCount(),
            project->milestoneCount(),
            project->getScopePoints(),
            build == projectBuilds_.end() ? "" : build->second->getName(),
            workflow == projectWorkflows_.end()
                ? 0
                : workflow->second->assetCount(),
            workflow == projectWorkflows_.end()
                ? 0
                : workflow->second->textureBudget(),
            workflow == projectWorkflows_.end()
                ? 0
                : workflow->second->dialogueCount(),
            workflow != projectWorkflows_.end()
                && workflow->second->narrativeReviewed(),
            workflow != projectWorkflows_.end()
                && workflow->second->productionPrepared(),
            workflow != projectWorkflows_.end()
                && workflow->second->contentPrepared(),
            workflow != projectWorkflows_.end()
                && workflow->second->systemsPrepared(),
            workflow != projectWorkflows_.end()
                && workflow->second->qualityPrepared(),
            team != projectTeams_.end(),
            workflow != projectWorkflows_.end(),
            build != projectBuilds_.end(),
            projectReleases_.find(projectId) != projectReleases_.end()
        };
        overviews.push_back(std::move(overview));
    }
    return overviews;
}

bool Studio::projectExists(int projectId) const noexcept {
    return projectId > 0
        && projectId <= static_cast<int>(projects_.size());
}
