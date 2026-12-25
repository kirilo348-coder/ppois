#pragma once

#include "Animation/Animation.h"
#include "Animator/Animator.h"
#include "Artist/Artist.h"
#include "Asset/Asset.h"
#include "AudioSystem/AudioSystem.h"
#include "Bug/Bug.h"
#include "Build/Build.h"
#include "Character/Character.h"
#include "Designer/Designer.h"
#include "Developer/Developer.h"
#include "DevelopmentTeam/DevelopmentTeam.h"
#include "Dialogue/Dialogue.h"
#include "Enemy/Enemy.h"
#include "Engine/Engine.h"
#include "GameProject/GameProject.h"
#include "GameScene/GameScene.h"
#include "InputSystem/InputSystem.h"
#include "Inventory/Inventory.h"
#include "Level/Level.h"
#include "Localization/Localization.h"
#include "MarketingCampaign/MarketingCampaign.h"
#include "Milestone/Milestone.h"
#include "Model/Model.h"
#include "NetworkSystem/NetworkSystem.h"
#include "ParticleEffect/ParticleEffect.h"
#include "PerformanceTest/PerformanceTest.h"
#include "PhysicsSystem/PhysicsSystem.h"
#include "Platform/Platform.h"
#include "Playtest/Playtest.h"
#include "Producer/Producer.h"
#include "QAEngineer/QAEngineer.h"
#include "Quest/Quest.h"
#include "Release/Release.h"
#include "Renderer/Renderer.h"
#include "Repository/Repository.h"
#include "SaveSystem/SaveSystem.h"
#include "ScrumMaster/ScrumMaster.h"
#include "SoundDesigner/SoundDesigner.h"
#include "SourceControl/SourceControl.h"
#include "Sprint/Sprint.h"
#include "StorePage/StorePage.h"
#include "Task/Task.h"
#include "Team/Team.h"
#include "TestCase/TestCase.h"
#include "TestPlan/TestPlan.h"
#include "Texture/Texture.h"
#include "UserStory/UserStory.h"
#include "Version/Version.h"
#include "Weapon/Weapon.h"
#include "Writer/Writer.h"

#include <tuple>

class DevelopmentWorkflow {
public:
    DevelopmentWorkflow(
        GameProject& project,
        DevelopmentTeam& developmentTeam,
        Team& team
    );
    bool execute();
    bool addAsset(const std::string& assetName, int textureBudgetMb);
    bool addDialogueLine(const std::string& dialogueLine);
    bool reviewNarrative();
    bool prepareProduction();
    bool prepareContent();
    bool configureSystems();
    bool completeQualityAndReleasePreparation();
    bool addDeveloperTask(const std::string& title);
    bool completeDeveloperTasks();
    bool startAndCloseSprint();
    bool addDesignConcept(const std::string& name);
    bool approveDesignLayout();
    bool addAnimation(const std::string& name);
    bool configureEngine();
    bool configureRenderer();
    bool configurePhysics(int collisionCount);
    bool configureAudio(const std::string& trackName, int mixLevel);
    bool configureInput(const std::string& binding);
    bool configureSaveSlot(const std::string& slotName);
    bool configureLocalization(const std::string& language);
    bool configureNetwork(int clientCount);
    bool addTestRequirement(const std::string& requirement);
    bool runTestCase(const std::string& testName);
    bool inspectBuild(const std::string& buildName);
    bool runPlaytest(const std::string& testerName);
    bool measurePerformance(int fps);
    bool enablePlatform(const std::string& platformName);
    bool publishStorePage(const std::string& title);
    bool productionPrepared() const noexcept;
    bool contentPrepared() const noexcept;
    bool systemsPrepared() const noexcept;
    bool qualityPrepared() const noexcept;
    bool removeAsset(const std::string& assetName);
    bool setTextureBudget(int textureBudgetMb);
    bool removeDialogueLine(const std::string& dialogueLine);
    std::vector<std::string> getAssets() const;
    std::vector<std::string> getDialogueLines() const;
    int assetCount() const noexcept;
    int textureBudget() const noexcept;
    int dialogueCount() const noexcept;
    bool narrativeReviewed() const noexcept;

private:
    GameProject& project_;
    DevelopmentTeam& developmentTeam_;
    Team& team_;
    std::tuple<
        Developer, Designer, Artist,
        Animator, SoundDesigner, Writer, Producer, ScrumMaster, Sprint,
        UserStory, Task, Bug, Milestone, Engine, Renderer, PhysicsSystem,
        AudioSystem, InputSystem, SaveSystem, Localization, NetworkSystem,
        GameScene, Level, Character, Enemy, Weapon, Inventory, Quest,
        Dialogue, Asset, Texture, Model, Animation, ParticleEffect, Build,
        Version, Repository, SourceControl, TestPlan, TestCase, QAEngineer,
        Playtest, PerformanceTest, Platform, StorePage, MarketingCampaign,
        Release
    > components_;
    bool completed_{false};
    bool productionPrepared_{false};
    bool contentPrepared_{false};
    bool systemsPrepared_{false};
    bool qualityPrepared_{false};
};
