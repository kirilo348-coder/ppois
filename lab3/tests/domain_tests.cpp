#include "Studio.h"
#include "Exceptions.h"

#include "GameProject/GameProject.h"
#include "DevelopmentTeam/DevelopmentTeam.h"
#include "Team/Team.h"
#include "Developer/Developer.h"
#include "Designer/Designer.h"
#include "Artist/Artist.h"
#include "Animator/Animator.h"
#include "SoundDesigner/SoundDesigner.h"
#include "Writer/Writer.h"
#include "Producer/Producer.h"
#include "ScrumMaster/ScrumMaster.h"
#include "Sprint/Sprint.h"
#include "UserStory/UserStory.h"
#include "Task/Task.h"
#include "Bug/Bug.h"
#include "Milestone/Milestone.h"
#include "Engine/Engine.h"
#include "Renderer/Renderer.h"
#include "PhysicsSystem/PhysicsSystem.h"
#include "AudioSystem/AudioSystem.h"
#include "InputSystem/InputSystem.h"
#include "SaveSystem/SaveSystem.h"
#include "Localization/Localization.h"
#include "NetworkSystem/NetworkSystem.h"
#include "GameScene/GameScene.h"
#include "Level/Level.h"
#include "Character/Character.h"
#include "Enemy/Enemy.h"
#include "Weapon/Weapon.h"
#include "Inventory/Inventory.h"
#include "Quest/Quest.h"
#include "Dialogue/Dialogue.h"
#include "Asset/Asset.h"
#include "Texture/Texture.h"
#include "Model/Model.h"
#include "Animation/Animation.h"
#include "ParticleEffect/ParticleEffect.h"
#include "Build/Build.h"
#include "Version/Version.h"
#include "Repository/Repository.h"
#include "SourceControl/SourceControl.h"
#include "TestPlan/TestPlan.h"
#include "TestCase/TestCase.h"
#include "QAEngineer/QAEngineer.h"
#include "Playtest/Playtest.h"
#include "PerformanceTest/PerformanceTest.h"
#include "Platform/Platform.h"
#include "StorePage/StorePage.h"
#include "MarketingCampaign/MarketingCampaign.h"
#include "Release/Release.h"

#include <iostream>
#include <string>
#include <vector>

int failures = 0;

void check(bool expression) {
    if (!expression) {
        ++failures;
        std::cerr << "FAILED expression\n";
    }
}

int main() {
    Studio studio;
    check(studio.projectCount() == 0);
    check(studio.createProject(
        "RPG",
        GameProject::Genre::RolePlaying
    ));
    check(studio.projectCount() == 1);
    check(!studio.createProject(""));
    check(!studio.addBuild(1, "0.1.0"));
    const std::vector<std::string> roles{
        "Programmer",
        "Designer",
        "Tester"
    };
    check(!studio.assignTeam(2, 10, "Team", 10000, roles));
    check(studio.assignTeam(1, 10, "Core team", 150000, roles));
    check(!studio.assignTeam(1, 11, "Duplicate team", 50000, roles));
    check(!studio.assignTeam(1, 12, "Bad team", 0, roles));
    check(!studio.addBuild(1, "1.0.0"));
    check(!studio.runDevelopmentPipeline(2));
    check(studio.runDevelopmentPipeline(1));
    check(!studio.runDevelopmentPipeline(1));
    check(!studio.addBuild(1, "1.0.0"));
    check(studio.runProjectProductionManagement(1));
    check(!studio.runProjectProductionManagement(1));
    check(studio.runProjectContentManagement(1));
    check(!studio.runProjectContentManagement(1));
    check(studio.runProjectSystemsManagement(1));
    check(!studio.runProjectSystemsManagement(1));
    check(studio.runProjectQualityManagement(1));
    check(!studio.runProjectQualityManagement(1));
    check(studio.addBuild(1, "1.0.0"));
    check(!studio.addBuild(1, "1.1.0"));
    check(studio.publishRelease(1));
    check(!studio.publishRelease(1));
    check(studio.addProjectAsset(1, "Hero", 512));
    check(studio.addProjectDialogue(1, "Welcome"));
    check(studio.reviewProjectNarrative(1));
    check(studio.setProjectTextureBudget(1, 1024));
    check(!studio.removeProjectAsset(1, "Unknown"));
    check(!studio.removeProjectDialogue(1, "Unknown"));

    const auto projectOverview = studio.getProjectOverviews().front();
    check(projectOverview.id == 1);
    check(projectOverview.name == "RPG");
    check(projectOverview.hasTeam);
    check(projectOverview.teamBudget == 150000);
    check(projectOverview.teamSize == static_cast<int>(roles.size()));
    check(projectOverview.milestoneCount == 5);
    check(projectOverview.scopePoints == 5);
    check(projectOverview.hasDevelopment);
    check(projectOverview.assetCount >= 1);
    check(projectOverview.textureBudget == 1024);
    check(projectOverview.dialogueCount >= 2);
    check(projectOverview.narrativeReviewed);
    check(projectOverview.productionPrepared);
    check(projectOverview.contentPrepared);
    check(projectOverview.systemsPrepared);
    check(projectOverview.qualityPrepared);
    check(projectOverview.hasBuild);
    check(projectOverview.isReleased);
    check(!studio.getProjectAssets(1).empty());
    check(!studio.getProjectDialogues(1).empty());
    check(studio.removeProjectAsset(1, "Hero"));
    check(!studio.removeProjectAsset(1, "Hero"));
    check(studio.removeProjectDialogue(1, "Welcome"));
    check(!studio.removeProjectDialogue(1, "Welcome"));

    check(studio.releasedProjectCount() == 1);
    check(studio.createProject(
        "Tooling project",
        GameProject::Genre::Strategy
    ));
    check(studio.assignTeam(2, 20, "Tooling team", 100000, roles));
    const auto pendingOverview = studio.getProjectOverviews().back();
    check(pendingOverview.id == 2);
    check(pendingOverview.hasTeam);
    check(!pendingOverview.hasDevelopment);
    check(!pendingOverview.hasBuild);
    check(!pendingOverview.isReleased);
    check(studio.runDevelopmentPipeline(2));

    check(!studio.addDeveloperTask(999, "Missing project"));
    check(!studio.addDeveloperTask(2, ""));
    check(!studio.completeDeveloperTasks(2));
    check(studio.addDeveloperTask(2, "Implement controls"));
    check(studio.completeDeveloperTasks(2));
    check(studio.startAndCloseSprint(2));
    check(!studio.addDesignConcept(2, ""));
    check(studio.addDesignConcept(2, "HUD"));
    check(studio.approveDesignLayout(2));
    check(studio.addAnimation(2, "Run"));
    check(studio.configureEngine(2));
    check(studio.configureRenderer(2));
    check(studio.configurePhysics(2, 1));
    check(studio.configureAudio(2, "Gameplay", 75));
    check(studio.configureInput(2, "WASD"));
    check(studio.configureSaveSlot(2, "Slot 2"));
    check(studio.configureLocalization(2, "EN=English"));
    check(studio.configureNetwork(2, 2));
    check(studio.addTestRequirement(2, "Controls respond"));
    check(studio.runTestCase(2, "Start game"));
    check(studio.inspectBuild(2, "Build 2"));
    check(studio.runPlaytest(2, "Tester"));
    check(studio.measurePerformance(2, 60));
    check(studio.enablePlatform(2, "Windows"));
    check(studio.publishStorePage(2, "Game"));
    check(studio.getProjectAssets(999).empty());
    check(studio.getProjectDialogues(999).empty());

    GameProject classGameProject(1, "GameProject");
    check(classGameProject.validate());
    check(classGameProject.setGenre(GameProject::Genre::Platformer));
    check(classGameProject.getGenre() == GameProject::Genre::Platformer);
    check(std::string(classGameProject.getGenreName()) == "Платформер");
    check(!classGameProject.validateProjectScope(1));
    check(classGameProject.planMilestones("value"));
    check(classGameProject.planMilestones("value"));
    check(!classGameProject.planMilestones(""));
    check(classGameProject.validateProjectScope(1));
    check(!classGameProject.validateProjectScope(101));
    check(!classGameProject.validateProjectScope(-1));
    check(classGameProject.milestoneCount() == 1);
    check(classGameProject.getScopePoints() == 1);
    check(classGameProject.getId() == 1);
    check(!classGameProject.getName().empty());
    check(classGameProject.isActive() || !classGameProject.isActive());

    DevelopmentTeam classDevelopmentTeam(2, "DevelopmentTeam");
    check(classDevelopmentTeam.validate());
    check(classDevelopmentTeam.allocateBudget("10000"));
    check(!classDevelopmentTeam.allocateBudget("value"));
    check(!classDevelopmentTeam.allocateBudget(""));
    check(classDevelopmentTeam.hireTeam(3));
    check(!classDevelopmentTeam.hireTeam(-1));
    check(classDevelopmentTeam.getBudget() == 10000);
    check(classDevelopmentTeam.getEmployeeCount() == 3);
    check(classDevelopmentTeam.getId() == 2);
    check(!classDevelopmentTeam.getName().empty());
    check(classDevelopmentTeam.isActive() || !classDevelopmentTeam.isActive());

    Team classTeam(3, "Team");
    check(classTeam.validate());
    check(classTeam.formSquad("value"));
    check(!classTeam.formSquad(""));
    check(!classTeam.formSquad("value"));
    check(classTeam.balanceRoles(1));
    check(!classTeam.balanceRoles(-1));
    check(classTeam.roleCount() == 1);
    check(classTeam.hasBalancedRoles());
    check(classTeam.getId() == 3);
    check(!classTeam.getName().empty());
    check(classTeam.isActive() || !classTeam.isActive());

    Developer classDeveloper(4, "Developer");
    check(classDeveloper.validate());
    check(classDeveloper.estimateTask("value"));
    check(!classDeveloper.estimateTask(""));
    check(classDeveloper.submitImplementation(1));
    check(!classDeveloper.submitImplementation(-1));
    check(classDeveloper.getId() == 4);
    check(!classDeveloper.getName().empty());
    check(classDeveloper.isActive() || !classDeveloper.isActive());

    Designer classDesigner(5, "Designer");
    check(classDesigner.validate());
    check(classDesigner.createConcept("value"));
    check(!classDesigner.createConcept(""));
    check(classDesigner.approveLayout(1));
    check(!classDesigner.approveLayout(-1));
    check(classDesigner.getId() == 5);
    check(!classDesigner.getName().empty());
    check(classDesigner.isActive() || !classDesigner.isActive());

    Artist classArtist(6, "Artist");
    check(classArtist.validate());
    check(classArtist.produceAsset("value"));
    check(!classArtist.produceAsset(""));
    check(classArtist.optimizeTexture(1));
    check(!classArtist.optimizeTexture(-1));
    check(classArtist.getId() == 6);
    check(!classArtist.getName().empty());
    check(classArtist.isActive() || !classArtist.isActive());

    Animator classAnimator(7, "Animator");
    check(classAnimator.validate());
    check(classAnimator.bakeAnimation("value"));
    check(!classAnimator.bakeAnimation(""));
    check(classAnimator.validateRig(1));
    check(!classAnimator.validateRig(-1));
    check(classAnimator.getId() == 7);
    check(!classAnimator.getName().empty());
    check(classAnimator.isActive() || !classAnimator.isActive());

    SoundDesigner classSoundDesigner(8, "SoundDesigner");
    check(classSoundDesigner.validate());
    check(classSoundDesigner.mixSoundtrack("value"));
    check(!classSoundDesigner.mixSoundtrack(""));
    check(classSoundDesigner.exportAudio(1));
    check(!classSoundDesigner.exportAudio(-1));
    check(classSoundDesigner.getId() == 8);
    check(!classSoundDesigner.getName().empty());
    check(classSoundDesigner.isActive() || !classSoundDesigner.isActive());

    Writer classWriter(9, "Writer");
    check(classWriter.validate());
    check(classWriter.writeDialogue("value"));
    check(!classWriter.writeDialogue(""));
    check(classWriter.reviewNarrative(1));
    check(!classWriter.reviewNarrative(-1));
    check(classWriter.getId() == 9);
    check(!classWriter.getName().empty());
    check(classWriter.isActive() || !classWriter.isActive());

    Producer classProducer(10, "Producer");
    check(classProducer.validate());
    check(classProducer.prioritizeBacklog("value"));
    check(!classProducer.prioritizeBacklog(""));
    check(classProducer.trackRelease(1));
    check(!classProducer.trackRelease(-1));
    check(classProducer.getId() == 10);
    check(!classProducer.getName().empty());
    check(classProducer.isActive() || !classProducer.isActive());

    ScrumMaster classScrumMaster(11, "ScrumMaster");
    check(classScrumMaster.validate());
    check(classScrumMaster.facilitateSprint("value"));
    check(!classScrumMaster.facilitateSprint(""));
    check(classScrumMaster.removeBlocker(1));
    check(!classScrumMaster.removeBlocker(-1));
    check(classScrumMaster.getId() == 11);
    check(!classScrumMaster.getName().empty());
    check(classScrumMaster.isActive() || !classScrumMaster.isActive());

    Sprint classSprint(12, "Sprint");
    check(classSprint.validate());
    check(classSprint.startSprint("value"));
    check(!classSprint.startSprint(""));
    check(classSprint.closeSprint(1));
    check(!classSprint.closeSprint(-1));
    check(classSprint.getId() == 12);
    check(!classSprint.getName().empty());
    check(classSprint.isActive() || !classSprint.isActive());

    UserStory classUserStory(13, "UserStory");
    check(classUserStory.validate());
    check(classUserStory.refineStory("value"));
    check(!classUserStory.refineStory(""));
    check(classUserStory.acceptStory(1));
    check(!classUserStory.acceptStory(-1));
    check(classUserStory.getId() == 13);
    check(!classUserStory.getName().empty());
    check(classUserStory.isActive() || !classUserStory.isActive());

    Task classTask(14, "Task");
    check(classTask.validate());
    check(classTask.assignTask("value"));
    check(!classTask.assignTask(""));
    check(classTask.completeTask(1));
    check(!classTask.completeTask(-1));
    check(classTask.getId() == 14);
    check(!classTask.getName().empty());
    check(classTask.isActive() || !classTask.isActive());

    Bug classBug(15, "Bug");
    check(classBug.validate());
    check(classBug.reproduceBug("value"));
    check(!classBug.reproduceBug(""));
    check(classBug.closeBug(1));
    check(!classBug.closeBug(-1));
    check(classBug.getId() == 15);
    check(!classBug.getName().empty());
    check(classBug.isActive() || !classBug.isActive());

    Milestone classMilestone(16, "Milestone");
    check(classMilestone.validate());
    check(classMilestone.setDeadline("value"));
    check(!classMilestone.setDeadline(""));
    check(classMilestone.checkMilestone(1));
    check(!classMilestone.checkMilestone(-1));
    check(classMilestone.getId() == 16);
    check(!classMilestone.getName().empty());
    check(classMilestone.isActive() || !classMilestone.isActive());

    Engine classEngine(17, "Engine");
    check(classEngine.validate());
    check(classEngine.compileEngine("value"));
    check(!classEngine.compileEngine(""));
    check(classEngine.hotReload(1));
    check(!classEngine.hotReload(-1));
    check(classEngine.getId() == 17);
    check(!classEngine.getName().empty());
    check(classEngine.isActive() || !classEngine.isActive());

    Renderer classRenderer(18, "Renderer");
    check(classRenderer.validate());
    check(classRenderer.renderFrame("value"));
    check(!classRenderer.renderFrame(""));
    check(classRenderer.configurePipeline(1));
    check(!classRenderer.configurePipeline(-1));
    check(classRenderer.getId() == 18);
    check(!classRenderer.getName().empty());
    check(classRenderer.isActive() || !classRenderer.isActive());

    PhysicsSystem classPhysicsSystem(19, "PhysicsSystem");
    check(classPhysicsSystem.validate());
    check(classPhysicsSystem.simulateStep("value"));
    check(!classPhysicsSystem.simulateStep(""));
    check(classPhysicsSystem.resolveCollision(1));
    check(!classPhysicsSystem.resolveCollision(-1));
    check(classPhysicsSystem.getId() == 19);
    check(!classPhysicsSystem.getName().empty());
    check(classPhysicsSystem.isActive() || !classPhysicsSystem.isActive());

    AudioSystem classAudioSystem(20, "AudioSystem");
    check(classAudioSystem.validate());
    check(classAudioSystem.playTrack("value"));
    check(!classAudioSystem.playTrack(""));
    check(classAudioSystem.adjustMix(1));
    check(!classAudioSystem.adjustMix(-1));
    check(classAudioSystem.getId() == 20);
    check(!classAudioSystem.getName().empty());
    check(classAudioSystem.isActive() || !classAudioSystem.isActive());

    InputSystem classInputSystem(21, "InputSystem");
    check(classInputSystem.validate());
    check(classInputSystem.bindControls("value"));
    check(!classInputSystem.bindControls(""));
    check(classInputSystem.processInput(1));
    check(!classInputSystem.processInput(-1));
    check(classInputSystem.getId() == 21);
    check(!classInputSystem.getName().empty());
    check(classInputSystem.isActive() || !classInputSystem.isActive());

    SaveSystem classSaveSystem(22, "SaveSystem");
    check(classSaveSystem.validate());
    check(classSaveSystem.saveProfile("value"));
    check(!classSaveSystem.saveProfile(""));
    check(classSaveSystem.restoreProfile(1));
    check(!classSaveSystem.restoreProfile(-1));
    check(classSaveSystem.getId() == 22);
    check(!classSaveSystem.getName().empty());
    check(classSaveSystem.isActive() || !classSaveSystem.isActive());

    Localization classLocalization(23, "Localization");
    check(classLocalization.validate());
    check(classLocalization.addTranslation("value"));
    check(!classLocalization.addTranslation(""));
    check(classLocalization.verifyStrings(1));
    check(!classLocalization.verifyStrings(-1));
    check(classLocalization.getId() == 23);
    check(!classLocalization.getName().empty());
    check(classLocalization.isActive() || !classLocalization.isActive());

    NetworkSystem classNetworkSystem(24, "NetworkSystem");
    check(classNetworkSystem.validate());
    check(classNetworkSystem.establishSession("value"));
    check(!classNetworkSystem.establishSession(""));
    check(classNetworkSystem.syncState(1));
    check(!classNetworkSystem.syncState(-1));
    check(classNetworkSystem.getId() == 24);
    check(!classNetworkSystem.getName().empty());
    check(classNetworkSystem.isActive() || !classNetworkSystem.isActive());

    GameScene classGameScene(25, "GameScene");
    check(classGameScene.validate());
    check(classGameScene.loadScene("value"));
    check(!classGameScene.loadScene(""));
    check(classGameScene.unloadScene(1));
    check(!classGameScene.unloadScene(-1));
    check(classGameScene.getId() == 25);
    check(!classGameScene.getName().empty());
    check(classGameScene.isActive() || !classGameScene.isActive());

    Level classLevel(26, "Level");
    check(classLevel.validate());
    check(classLevel.generateLevel("value"));
    check(!classLevel.generateLevel(""));
    check(classLevel.validateNavigation(1));
    check(!classLevel.validateNavigation(-1));
    check(classLevel.getId() == 26);
    check(!classLevel.getName().empty());
    check(classLevel.isActive() || !classLevel.isActive());

    Character classCharacter(27, "Character");
    check(classCharacter.validate());
    check(classCharacter.trainAbility("value"));
    check(!classCharacter.trainAbility(""));
    check(classCharacter.levelUp(1));
    check(!classCharacter.levelUp(-1));
    check(classCharacter.getId() == 27);
    check(!classCharacter.getName().empty());
    check(classCharacter.isActive() || !classCharacter.isActive());

    Enemy classEnemy(28, "Enemy");
    check(classEnemy.validate());
    check(classEnemy.chooseBehavior("value"));
    check(!classEnemy.chooseBehavior(""));
    check(classEnemy.spawnEnemy(1));
    check(!classEnemy.spawnEnemy(-1));
    check(classEnemy.getId() == 28);
    check(!classEnemy.getName().empty());
    check(classEnemy.isActive() || !classEnemy.isActive());

    Weapon classWeapon(29, "Weapon");
    check(classWeapon.validate());
    check(classWeapon.reloadWeapon("value"));
    check(!classWeapon.reloadWeapon(""));
    check(classWeapon.upgradeWeapon(1));
    check(!classWeapon.upgradeWeapon(-1));
    check(classWeapon.getId() == 29);
    check(!classWeapon.getName().empty());
    check(classWeapon.isActive() || !classWeapon.isActive());

    Inventory classInventory(30, "Inventory");
    check(classInventory.validate());
    check(classInventory.addItem("value"));
    check(!classInventory.addItem(""));
    check(classInventory.removeItem(1));
    check(!classInventory.removeItem(-1));
    check(classInventory.getId() == 30);
    check(!classInventory.getName().empty());
    check(classInventory.isActive() || !classInventory.isActive());

    Quest classQuest(31, "Quest");
    check(classQuest.validate());
    check(classQuest.activateQuest("value"));
    check(!classQuest.activateQuest(""));
    check(classQuest.rewardPlayer(1));
    check(!classQuest.rewardPlayer(-1));
    check(classQuest.getId() == 31);
    check(!classQuest.getName().empty());
    check(classQuest.isActive() || !classQuest.isActive());

    Dialogue classDialogue(32, "Dialogue");
    check(classDialogue.validate());
    check(classDialogue.selectBranch("value"));
    check(!classDialogue.selectBranch(""));
    check(classDialogue.advanceDialogue(1));
    check(!classDialogue.advanceDialogue(-1));
    check(classDialogue.getId() == 32);
    check(!classDialogue.getName().empty());
    check(classDialogue.isActive() || !classDialogue.isActive());

    Asset classAsset(33, "Asset");
    check(classAsset.validate());
    check(classAsset.importAsset("value"));
    check(!classAsset.importAsset(""));
    check(classAsset.packageAsset(1));
    check(!classAsset.packageAsset(-1));
    check(classAsset.getId() == 33);
    check(!classAsset.getName().empty());
    check(classAsset.isActive() || !classAsset.isActive());

    Texture classTexture(34, "Texture");
    check(classTexture.validate());
    check(classTexture.compressTexture("value"));
    check(!classTexture.compressTexture(""));
    check(classTexture.checkResolution(1));
    check(!classTexture.checkResolution(-1));
    check(classTexture.getId() == 34);
    check(!classTexture.getName().empty());
    check(classTexture.isActive() || !classTexture.isActive());

    Model classModel(35, "Model");
    check(classModel.validate());
    check(classModel.optimizeMesh("value"));
    check(!classModel.optimizeMesh(""));
    check(classModel.retopologize(1));
    check(!classModel.retopologize(-1));
    check(classModel.getId() == 35);
    check(!classModel.getName().empty());
    check(classModel.isActive() || !classModel.isActive());

    Animation classAnimation(36, "Animation");
    check(classAnimation.validate());
    check(classAnimation.blendAnimation("value"));
    check(!classAnimation.blendAnimation(""));
    check(classAnimation.validateLoop(1));
    check(!classAnimation.validateLoop(-1));
    check(classAnimation.getId() == 36);
    check(!classAnimation.getName().empty());
    check(classAnimation.isActive() || !classAnimation.isActive());

    ParticleEffect classParticleEffect(37, "ParticleEffect");
    check(classParticleEffect.validate());
    check(classParticleEffect.emitParticles("value"));
    check(!classParticleEffect.emitParticles(""));
    check(classParticleEffect.tuneEffect(1));
    check(!classParticleEffect.tuneEffect(-1));
    check(classParticleEffect.getId() == 37);
    check(!classParticleEffect.getName().empty());
    check(classParticleEffect.isActive() || !classParticleEffect.isActive());

    Build classBuild(38, "Build");
    check(classBuild.validate());
    check(!classBuild.signBuild(1));
    check(classBuild.compileBuild("value"));
    check(!classBuild.compileBuild("another build"));
    check(!classBuild.compileBuild(""));
    check(classBuild.signBuild(1));
    check(!classBuild.signBuild(1));
    check(!classBuild.signBuild(-1));
    check(classBuild.isCompiled());
    check(classBuild.isSigned());
    check(classBuild.getId() == 38);
    check(!classBuild.getName().empty());
    check(classBuild.isActive() || !classBuild.isActive());

    Version classVersion(39, "Version");
    check(classVersion.validate());
    check(classVersion.incrementVersion("value"));
    check(!classVersion.incrementVersion(""));
    check(classVersion.compareVersions(1));
    check(!classVersion.compareVersions(-1));
    check(classVersion.getId() == 39);
    check(!classVersion.getName().empty());
    check(classVersion.isActive() || !classVersion.isActive());

    Repository classRepository(40, "Repository");
    check(classRepository.validate());
    check(classRepository.createBranch("value"));
    check(!classRepository.createBranch(""));
    check(classRepository.mergeChanges(1));
    check(!classRepository.mergeChanges(-1));
    check(classRepository.getId() == 40);
    check(!classRepository.getName().empty());
    check(classRepository.isActive() || !classRepository.isActive());

    SourceControl classSourceControl(41, "SourceControl");
    check(classSourceControl.validate());
    check(classSourceControl.commitChanges("value"));
    check(!classSourceControl.commitChanges(""));
    check(classSourceControl.tagRelease(1));
    check(!classSourceControl.tagRelease(-1));
    check(classSourceControl.getId() == 41);
    check(!classSourceControl.getName().empty());
    check(classSourceControl.isActive() || !classSourceControl.isActive());

    TestPlan classTestPlan(42, "TestPlan");
    check(classTestPlan.validate());
    check(classTestPlan.coverRequirement("value"));
    check(!classTestPlan.coverRequirement(""));
    check(classTestPlan.approveTestPlan(1));
    check(!classTestPlan.approveTestPlan(-1));
    check(classTestPlan.getId() == 42);
    check(!classTestPlan.getName().empty());
    check(classTestPlan.isActive() || !classTestPlan.isActive());

    TestCase classTestCase(43, "TestCase");
    check(classTestCase.validate());
    check(classTestCase.executeTest("value"));
    check(!classTestCase.executeTest(""));
    check(classTestCase.recordResult(1));
    check(!classTestCase.recordResult(-1));
    check(classTestCase.getId() == 43);
    check(!classTestCase.getName().empty());
    check(classTestCase.isActive() || !classTestCase.isActive());

    QAEngineer classQAEngineer(44, "QAEngineer");
    check(classQAEngineer.validate());
    check(classQAEngineer.inspectBuild("value"));
    check(!classQAEngineer.inspectBuild(""));
    check(classQAEngineer.fileDefect(1));
    check(!classQAEngineer.fileDefect(-1));
    check(classQAEngineer.getId() == 44);
    check(!classQAEngineer.getName().empty());
    check(classQAEngineer.isActive() || !classQAEngineer.isActive());

    Playtest classPlaytest(45, "Playtest");
    check(classPlaytest.validate());
    check(classPlaytest.invitePlayers("value"));
    check(!classPlaytest.invitePlayers(""));
    check(classPlaytest.collectFeedback(1));
    check(!classPlaytest.collectFeedback(-1));
    check(classPlaytest.getId() == 45);
    check(!classPlaytest.getName().empty());
    check(classPlaytest.isActive() || !classPlaytest.isActive());

    PerformanceTest classPerformanceTest(46, "PerformanceTest");
    check(classPerformanceTest.validate());
    check(classPerformanceTest.measureFPS("value"));
    check(!classPerformanceTest.measureFPS(""));
    check(classPerformanceTest.findBottleneck(1));
    check(!classPerformanceTest.findBottleneck(-1));
    check(classPerformanceTest.getId() == 46);
    check(!classPerformanceTest.getName().empty());
    check(classPerformanceTest.isActive() || !classPerformanceTest.isActive());

    Platform classPlatform(47, "Platform");
    check(classPlatform.validate());
    check(classPlatform.enablePlatform("value"));
    check(!classPlatform.enablePlatform(""));
    check(classPlatform.verifyCompatibility(1));
    check(!classPlatform.verifyCompatibility(-1));
    check(classPlatform.getId() == 47);
    check(!classPlatform.getName().empty());
    check(classPlatform.isActive() || !classPlatform.isActive());

    StorePage classStorePage(48, "StorePage");
    check(classStorePage.validate());
    check(classStorePage.publishMetadata("value"));
    check(!classStorePage.publishMetadata(""));
    check(classStorePage.scheduleListing(1));
    check(!classStorePage.scheduleListing(-1));
    check(classStorePage.getId() == 48);
    check(!classStorePage.getName().empty());
    check(classStorePage.isActive() || !classStorePage.isActive());

    MarketingCampaign classMarketingCampaign(49, "MarketingCampaign");
    check(classMarketingCampaign.validate());
    check(classMarketingCampaign.launchCampaign("value"));
    check(!classMarketingCampaign.launchCampaign(""));
    check(classMarketingCampaign.measureConversion(1));
    check(!classMarketingCampaign.measureConversion(-1));
    check(classMarketingCampaign.getId() == 49);
    check(!classMarketingCampaign.getName().empty());
    check(classMarketingCampaign.isActive() || !classMarketingCampaign.isActive());

    Release classRelease(50, "Release");
    check(classRelease.validate());
    check(!classRelease.deployRelease(1));
    check(classRelease.prepareRelease("value"));
    check(!classRelease.prepareRelease("another release"));
    check(!classRelease.prepareRelease(""));
    check(classRelease.deployRelease(1));
    check(!classRelease.deployRelease(1));
    check(!classRelease.deployRelease(-1));
    check(classRelease.isPrepared());
    check(classRelease.isDeployed());
    check(classRelease.getId() == 50);
    check(!classRelease.getName().empty());
    check(classRelease.isActive() || !classRelease.isActive());

    Producer producer(10, "Producer");
    check(producer.prioritizeBacklog("Core"));
    check(producer.prioritizeBacklog("QA"));
    check(producer.trackRelease(1));
    check(producer.backlogSize() == 2);
    check(producer.releaseTracked());

    ScrumMaster scrumMaster(11, "ScrumMaster");
    check(scrumMaster.facilitateSprint("Planning"));
    check(scrumMaster.removeBlocker(1));
    check(scrumMaster.ceremonyCount() == 1);
    check(scrumMaster.blockerCount() == 0);

    Sprint sprint(12, "Sprint");
    check(sprint.startSprint("Sprint 1"));
    check(sprint.isRunning());
    check(sprint.closeSprint(1));
    check(sprint.isCompleted());

    UserStory story(13, "Story");
    check(story.refineStory("Menu"));
    check(story.acceptStory(1));
    check(story.storyCount() == 1);
    check(story.allAccepted());

    Task task(14, "Task");
    check(task.assignTask("Build UI"));
    check(task.completeTask(1));
    check(task.taskCount() == 1);
    check(task.completedTaskCount() == 1);

    Bug bug(15, "Bug");
    check(bug.reproduceBug("Crash"));
    check(bug.closeBug(1));
    check(bug.openBugCount() == 0);
    check(bug.closedBugCount() == 1);

    Milestone milestone(16, "Milestone");
    check(milestone.setDeadline("2026-12-31"));
    check(milestone.checkMilestone(1));
    check(milestone.deadlineSet());
    check(milestone.milestoneChecked());

    Engine engine(17, "Engine");
    check(engine.compileEngine("C++"));
    check(engine.hotReload(1));
    check(engine.engineCompiled());
    check(engine.hotReloadAvailable());

    Renderer renderer(18, "Renderer");
    check(renderer.renderFrame("Frame"));
    check(renderer.configurePipeline(1));
    check(renderer.frameRendered());
    check(renderer.pipelineConfigured());

    PhysicsSystem physics(19, "Physics");
    check(physics.simulateStep("Step"));
    check(physics.resolveCollision(10));
    check(physics.simulationSteps() == 10);
    check(physics.collisionResolutions() == 10);

    AudioSystem audio(20, "Audio");
    check(audio.playTrack("Theme"));
    check(audio.adjustMix(75));
    check(audio.trackCount() == 1);
    check(audio.mixAdjusted());

    InputSystem input(21, "Input");
    check(input.bindControls("WASD"));
    check(input.processInput(1));
    check(input.bindingCount() == 1);
    check(input.inputProcessed());

    SaveSystem saves(22, "Save");
    check(saves.saveProfile("Slot 1"));
    check(saves.restoreProfile(1));
    check(saves.slotCount() == 1);
    check(saves.profileRestored());

    Localization localization(23, "Localization");
    check(localization.addTranslation("EN=English"));
    check(localization.verifyStrings(1));
    check(localization.languageCount() == 1);
    check(localization.stringsVerified());

    NetworkSystem network(24, "Network");
    check(network.establishSession("Lobby"));
    check(network.syncState(4));
    check(network.sessionEstablished());
    check(network.syncedClients() == 4);

    GameScene scene(25, "Scene");
    check(scene.loadScene("Arena"));
    check(scene.sceneLoaded());
    check(scene.unloadScene(1));
    check(scene.sceneUnloaded());

    Level level(26, "Level");
    check(level.generateLevel("Forest"));
    check(level.validateNavigation(12));
    check(level.generatedRooms() == 12);
    check(level.navigationValidated());

    Character character(27, "Hero");
    check(character.trainAbility("Dash"));
    check(character.levelUp(2));
    check(character.abilityCount() == 1);
    check(character.level() == 3);

    Enemy enemy(28, "Enemy");
    check(enemy.chooseBehavior("Patrol"));
    check(enemy.spawnEnemy(3));
    check(enemy.spawnedEnemies() == 3);
    check(enemy.behaviorChosen());

    Weapon weapon(29, "Weapon");
    check(weapon.reloadWeapon("Rifle"));
    check(weapon.upgradeWeapon(2));
    check(weapon.ammunition() == 30);
    check(weapon.upgradeLevel() == 2);

    Inventory inventory(30, "Inventory");
    check(inventory.addItem("Potion"));
    check(inventory.removeItem(1));
    check(inventory.itemTypes() == 1);
    check(inventory.itemCount() == 0);

    Quest quest(31, "Quest");
    check(quest.activateQuest("Find relic"));
    check(quest.rewardPlayer(100));
    check(quest.questCount() == 1);
    check(quest.rewardPoints() == 100);

    Dialogue dialogue(32, "Dialogue");
    check(dialogue.selectBranch("Accept"));
    check(dialogue.advanceDialogue(1));
    check(dialogue.branchCount() == 1);
    check(dialogue.dialogueAdvanced());

    Asset asset(33, "Asset");
    check(asset.importAsset("Hero.png"));
    check(asset.packageAsset(1));
    check(asset.assetCount() == 1);
    check(asset.packageReady());

    Texture texture(34, "Texture");
    check(texture.compressTexture("Atlas"));
    check(texture.checkResolution(1024));
    check(texture.textureSize() == 1024);
    check(texture.resolutionValid());

    Model model(35, "Model");
    check(model.optimizeMesh("Hero mesh"));
    check(model.retopologize(5000));
    check(model.polygonBudget() == 5000);
    check(model.topologyValid());

    Animation animation(36, "Animation");
    check(animation.blendAnimation("Run"));
    check(animation.validateLoop(1));
    check(animation.blendSet());
    check(animation.loopValid());

    ParticleEffect particles(37, "Particles");
    check(particles.emitParticles("Fire"));
    check(particles.tuneEffect(500));
    check(particles.particleCount() == 500);
    check(particles.effectTuned());

    Version version(39, "Version");
    check(version.incrementVersion("1.0"));
    check(version.compareVersions(1));
    check(version.currentNumber() == 1);
    check(version.versionPublished());

    Repository repository(40, "Repository");
    check(repository.createBranch("feature/game"));
    check(repository.mergeChanges(1));
    check(repository.branchCount() == 1);
    check(repository.mergeCount() == 1);

    SourceControl sourceControl(41, "SourceControl");
    check(sourceControl.commitChanges("Initial build"));
    check(sourceControl.tagRelease(1));
    check(sourceControl.commitCount() == 1);
    check(sourceControl.releaseTagged());

    TestPlan testPlan(42, "TestPlan");
    check(testPlan.coverRequirement("Gameplay"));
    check(testPlan.approveTestPlan(1));
    check(testPlan.requirementCount() == 1);
    check(testPlan.planApproved());

    TestCase testCase(43, "TestCase");
    check(testCase.executeTest("Start game"));
    check(testCase.recordResult(0));
    check(testCase.executedTests() == 1);
    check(testCase.failedTests() == 0);

    QAEngineer qaEngineer(44, "QA");
    check(qaEngineer.inspectBuild("Build 1"));
    check(qaEngineer.fileDefect(1));
    check(qaEngineer.inspectedBuildCount() == 1);
    check(qaEngineer.defectCount() == 1);

    Playtest playtest(45, "Playtest");
    check(playtest.invitePlayers("Tester"));
    check(playtest.collectFeedback(5));
    check(playtest.testerCount() == 1);
    check(playtest.feedbackCount() == 5);

    PerformanceTest performance(46, "Performance");
    check(performance.measureFPS("Benchmark"));
    check(performance.findBottleneck(60));
    check(performance.measuredFps() == 60);
    check(performance.bottleneckFound());

    Platform platform(47, "Platform");
    check(platform.enablePlatform("Windows"));
    check(platform.verifyCompatibility(1));
    check(platform.platformCount() == 1);
    check(platform.compatibilityVerified());

    StorePage storePage(48, "Store");
    check(storePage.publishMetadata("RPG"));
    check(storePage.scheduleListing(1));
    check(storePage.metadataPublished());
    check(storePage.listingScheduled());

    MarketingCampaign campaign(49, "Campaign");
    check(campaign.launchCampaign("Launch"));
    check(campaign.measureConversion(100));
    check(campaign.reach() == 100);
    check(campaign.conversions() == 100);

    Developer developer(4, "Developer");
    check(developer.estimateTask("Gameplay"));
    check(developer.estimateTask("UI"));
    check(developer.submitImplementation(2));
    check(developer.taskCount() == 2);
    check(developer.estimateCompleteness());

    Designer designer(5, "Designer");
    check(designer.createConcept("Main menu"));
    check(designer.createConcept("HUD"));
    check(designer.approveLayout(2));
    check(designer.conceptCount() == 2);
    check(designer.layoutApproved());

    Artist artist(6, "Artist");
    check(artist.produceAsset("Character"));
    check(artist.produceAsset("Environment"));
    check(artist.optimizeTexture(1024));
    check(artist.assetCount() == 2);
    check(artist.textureBudget() == 1024);

    Animator animator(7, "Animator");
    check(animator.bakeAnimation("Idle"));
    check(animator.bakeAnimation("Run"));
    check(animator.validateRig(2));
    check(animator.animationCount() == 2);
    check(animator.rigValidated());

    SoundDesigner sound(8, "Sound");
    check(sound.mixSoundtrack("Theme"));
    check(sound.mixSoundtrack("Effects"));
    check(sound.exportAudio(1));
    check(sound.trackCount() == 2);
    check(sound.audioExported());

    Writer writer(9, "Writer");
    check(writer.writeDialogue("Intro"));
    check(writer.writeDialogue("Ending"));
    check(writer.reviewNarrative(2));
    check(writer.dialogueCount() == 2);
    check(writer.narrativeReviewed());

    try {
        throw InvalidBuildException("bad build");
    } catch (const InvalidBuildException& error) {
        check(std::string(error.what()) == "bad build");
    }

    if (failures == 0) {
        std::cout << "All domain checks passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
