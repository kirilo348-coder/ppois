#include "DevelopmentWorkflow.h"

#include <tuple>

namespace {

constexpr int readyStatus = 1;
constexpr int plannedProjectScope = 5;

}

DevelopmentWorkflow::DevelopmentWorkflow(
    GameProject& project,
    DevelopmentTeam& developmentTeam,
    Team& team
)
    : project_(project), developmentTeam_(developmentTeam), team_(team) {}

bool DevelopmentWorkflow::execute() {
    if (completed_) {
        return false;
    }

#define RUN_COMPONENT(Type, firstAction, secondAction, workItem) \
    if (!std::get<Type>(components_).firstAction(workItem) \
        || !std::get<Type>(components_).secondAction(readyStatus)) { \
        return false; \
    }

    if (!project_.planMilestones("Планирование")
        || !project_.planMilestones("Производство")
        || !project_.planMilestones("Сборка")
        || !project_.planMilestones("Релиз")
        || !project_.validateProjectScope(plannedProjectScope)) {
        return false;
    }

    const char* genreFocus = "универсальная подготовка";
    if (project_.getGenre() == GameProject::Genre::RolePlaying) {
        genreFocus = "сюжет, квесты и характеристики героя";
    } else if (project_.getGenre() == GameProject::Genre::Platformer) {
        genreFocus = "уровни, физика и анимация движения";
    } else if (project_.getGenre() == GameProject::Genre::Strategy) {
        genreFocus = "карты, ресурсы и сетевые сценарии";
    }
    project_.planMilestones(genreFocus);
    if (!developmentTeam_.isActive()
        || developmentTeam_.getBudget() <= 0
        || developmentTeam_.getEmployeeCount()
            != static_cast<int>(team_.roleCount())
        || !team_.hasBalancedRoles()) {
        return false;
    }

#undef RUN_COMPONENT
    completed_ = true;
    return true;
}

bool DevelopmentWorkflow::prepareProduction() {
    if (productionPrepared_) {
        return false;
    }

    Developer& developer = std::get<Developer>(components_);
    Producer& producer = std::get<Producer>(components_);
    ScrumMaster& scrumMaster = std::get<ScrumMaster>(components_);
    Sprint& sprint = std::get<Sprint>(components_);
    UserStory& story = std::get<UserStory>(components_);
    Task& task = std::get<Task>(components_);
    Bug& bug = std::get<Bug>(components_);
    Milestone& milestone = std::get<Milestone>(components_);
    Repository& repository = std::get<Repository>(components_);
    SourceControl& sourceControl = std::get<SourceControl>(components_);

    if (!developer.estimateTask("Основной игровой цикл")
        || !developer.submitImplementation(1)
        || !producer.prioritizeBacklog("Игровой релиз")
        || !producer.trackRelease(1)
        || !scrumMaster.facilitateSprint("Спринт разработки")
        || !scrumMaster.removeBlocker(1)
        || !sprint.startSprint("Спринт производства")
        || !sprint.closeSprint(1)
        || !story.refineStory("Основной сценарий игрока")
        || !story.acceptStory(1)
        || !task.assignTask("Реализовать основной игровой цикл")
        || !task.completeTask(1)
        || !bug.reproduceBug("Отсутствие критических дефектов")
        || !bug.closeBug(1)
        || !milestone.setDeadline("Дата релиза")
        || !milestone.checkMilestone(1)
        || !repository.createBranch("release")
        || !repository.mergeChanges(1)
        || !sourceControl.commitChanges("Production ready")
        || !sourceControl.tagRelease(1)) {
        return false;
    }
    productionPrepared_ = true;
    return true;
}

bool DevelopmentWorkflow::prepareContent() {
    if (contentPrepared_) {
        return false;
    }

    Designer& designer = std::get<Designer>(components_);
    Artist& artist = std::get<Artist>(components_);
    Animator& animator = std::get<Animator>(components_);
    SoundDesigner& sound = std::get<SoundDesigner>(components_);
    Writer& writer = std::get<Writer>(components_);
    Character& character = std::get<Character>(components_);
    Enemy& enemy = std::get<Enemy>(components_);
    Weapon& weapon = std::get<Weapon>(components_);
    Inventory& inventory = std::get<Inventory>(components_);
    Quest& quest = std::get<Quest>(components_);
    Dialogue& dialogue = std::get<Dialogue>(components_);
    GameScene& scene = std::get<GameScene>(components_);
    Level& level = std::get<Level>(components_);
    Asset& asset = std::get<Asset>(components_);
    Texture& texture = std::get<Texture>(components_);
    Model& model = std::get<Model>(components_);
    Animation& animation = std::get<Animation>(components_);
    ParticleEffect& particles = std::get<ParticleEffect>(components_);

    if (!designer.createConcept("Основной интерфейс")
        || !designer.approveLayout(1)
        || !artist.produceAsset("Главный ассет")
        || !artist.optimizeTexture(1024)
        || !animator.bakeAnimation("Idle")
        || !animator.validateRig(1)
        || !sound.mixSoundtrack("Основной саундтрек")
        || !sound.exportAudio(1)
        || !writer.writeDialogue("Начальная реплика")
        || !writer.reviewNarrative(1)
        || !character.trainAbility("Базовое умение")
        || !character.levelUp(1)
        || !enemy.chooseBehavior("Патрулирование")
        || !enemy.spawnEnemy(1)
        || !weapon.reloadWeapon("Основное оружие")
        || !weapon.upgradeWeapon(1)
        || !inventory.addItem("Пояснительный предмет")
        || !inventory.removeItem(1)
        || !quest.activateQuest("Первое задание")
        || !quest.rewardPlayer(100)
        || !dialogue.selectBranch("Начало")
        || !dialogue.advanceDialogue(1)
        || !scene.loadScene("Основная сцена")
        || !scene.unloadScene(1)
        || !level.generateLevel("Основной уровень")
        || !level.validateNavigation(10)
        || !asset.importAsset("packaged-assets")
        || !asset.packageAsset(1)
        || !texture.compressTexture("Atlas")
        || !texture.checkResolution(1024)
        || !model.optimizeMesh("Основная модель")
        || !model.retopologize(1000)
        || !animation.blendAnimation("Run")
        || !animation.validateLoop(1)
        || !particles.emitParticles("Основной эффект")
        || !particles.tuneEffect(100)) {
        return false;
    }
    contentPrepared_ = true;
    return true;
}

bool DevelopmentWorkflow::configureSystems() {
    if (systemsPrepared_) {
        return false;
    }

    Engine& engine = std::get<Engine>(components_);
    Renderer& renderer = std::get<Renderer>(components_);
    PhysicsSystem& physics = std::get<PhysicsSystem>(components_);
    AudioSystem& audio = std::get<AudioSystem>(components_);
    InputSystem& input = std::get<InputSystem>(components_);
    SaveSystem& saves = std::get<SaveSystem>(components_);
    Localization& localization = std::get<Localization>(components_);
    NetworkSystem& network = std::get<NetworkSystem>(components_);

    if (!engine.compileEngine("Основной движок")
        || !engine.hotReload(1)
        || !renderer.renderFrame("Основной кадр")
        || !renderer.configurePipeline(1)
        || !physics.simulateStep("Физический шаг")
        || !physics.resolveCollision(1)
        || !audio.playTrack("Gameplay audio")
        || !audio.adjustMix(75)
        || !input.bindControls("WASD")
        || !input.processInput(1)
        || !saves.saveProfile("Slot 1")
        || !saves.restoreProfile(1)
        || !localization.addTranslation("RU=Русский")
        || !localization.verifyStrings(1)
        || !network.establishSession("Lobby")
        || !network.syncState(1)) {
        return false;
    }
    systemsPrepared_ = true;
    return true;
}

bool DevelopmentWorkflow::completeQualityAndReleasePreparation() {
    if (qualityPrepared_) {
        return false;
    }

    Build& build = std::get<Build>(components_);
    Version& version = std::get<Version>(components_);
    TestPlan& testPlan = std::get<TestPlan>(components_);
    TestCase& testCase = std::get<TestCase>(components_);
    QAEngineer& qa = std::get<QAEngineer>(components_);
    Playtest& playtest = std::get<Playtest>(components_);
    PerformanceTest& performance = std::get<PerformanceTest>(components_);
    Platform& platform = std::get<Platform>(components_);
    StorePage& store = std::get<StorePage>(components_);
    MarketingCampaign& campaign = std::get<MarketingCampaign>(components_);
    Release& release = std::get<Release>(components_);

    if (!build.compileBuild("1.0.0")
        || !build.signBuild(1)
        || !version.incrementVersion("1.0.0")
        || !version.compareVersions(1)
        || !testPlan.coverRequirement("Основной сценарий")
        || !testPlan.approveTestPlan(1)
        || !testCase.executeTest("Старт проекта")
        || !testCase.recordResult(0)
        || !qa.inspectBuild("Build 1")
        || !qa.fileDefect(0)
        || !playtest.invitePlayers("Тестировщик")
        || !playtest.collectFeedback(1)
        || !performance.measureFPS("Benchmark")
        || !performance.findBottleneck(60)
        || !platform.enablePlatform("Windows")
        || !platform.verifyCompatibility(1)
        || !store.publishMetadata("Страница игры")
        || !store.scheduleListing(1)
        || !campaign.launchCampaign("Старт кампании")
        || !campaign.measureConversion(1)
        || !release.prepareRelease("Релизная версия")
        || !release.deployRelease(1)) {
        return false;
    }
    qualityPrepared_ = true;
    return true;
}

bool DevelopmentWorkflow::productionPrepared() const noexcept {
    return productionPrepared_;
}

bool DevelopmentWorkflow::contentPrepared() const noexcept {
    return contentPrepared_;
}

bool DevelopmentWorkflow::systemsPrepared() const noexcept {
    return systemsPrepared_;
}

bool DevelopmentWorkflow::qualityPrepared() const noexcept {
    return qualityPrepared_;
}

bool DevelopmentWorkflow::addDeveloperTask(const std::string& title) {
    return std::get<Developer>(components_)
        .estimateTask(title);
}

bool DevelopmentWorkflow::completeDeveloperTasks() {
    Developer& developer = std::get<Developer>(components_);
    const int taskCount = developer.taskCount();
    return taskCount > 0
        && developer.submitImplementation(taskCount);
}

bool DevelopmentWorkflow::startAndCloseSprint() {
    Sprint& sprint = std::get<Sprint>(components_);
    return sprint.startSprint("Игровой спринт")
        && sprint.closeSprint(1);
}

bool DevelopmentWorkflow::addDesignConcept(const std::string& name) {
    return std::get<Designer>(components_)
        .createConcept(name);
}

bool DevelopmentWorkflow::approveDesignLayout() {
    Designer& designer = std::get<Designer>(components_);
    const int conceptCount = designer.conceptCount();
    return conceptCount > 0
        && designer.approveLayout(conceptCount);
}

bool DevelopmentWorkflow::addAnimation(const std::string& name) {
    return std::get<Animator>(components_)
        .bakeAnimation(name);
}

bool DevelopmentWorkflow::configureEngine() {
    Engine& engine = std::get<Engine>(components_);
    return engine.compileEngine("Игровой движок")
        && engine.hotReload(1);
}

bool DevelopmentWorkflow::configureRenderer() {
    Renderer& renderer = std::get<Renderer>(components_);
    return renderer.renderFrame("Главный кадр")
        && renderer.configurePipeline(1);
}

bool DevelopmentWorkflow::configurePhysics(int collisionCount) {
    PhysicsSystem& physics = std::get<PhysicsSystem>(components_);
    return physics.simulateStep("Физический шаг")
        && physics.resolveCollision(collisionCount);
}

bool DevelopmentWorkflow::configureAudio(
    const std::string& trackName,
    int mixLevel
) {
    AudioSystem& audio = std::get<AudioSystem>(components_);
    return audio.playTrack(trackName)
        && audio.adjustMix(mixLevel);
}

bool DevelopmentWorkflow::configureInput(const std::string& binding) {
    InputSystem& input = std::get<InputSystem>(components_);
    return input.bindControls(binding)
        && input.processInput(1);
}

bool DevelopmentWorkflow::configureSaveSlot(const std::string& slotName) {
    SaveSystem& saves = std::get<SaveSystem>(components_);
    return saves.saveProfile(slotName)
        && saves.restoreProfile(1);
}

bool DevelopmentWorkflow::configureLocalization(
    const std::string& language
) {
    Localization& localization = std::get<Localization>(components_);
    return localization.addTranslation(language)
        && localization.verifyStrings(1);
}

bool DevelopmentWorkflow::configureNetwork(int clientCount) {
    NetworkSystem& network = std::get<NetworkSystem>(components_);
    return network.establishSession("Игровая сессия")
        && network.syncState(clientCount);
}

bool DevelopmentWorkflow::addTestRequirement(
    const std::string& requirement
) {
    TestPlan& testPlan = std::get<TestPlan>(components_);
    return testPlan.coverRequirement(requirement);
}

bool DevelopmentWorkflow::runTestCase(const std::string& testName) {
    TestCase& testCase = std::get<TestCase>(components_);
    return testCase.executeTest(testName)
        && testCase.recordResult(0);
}

bool DevelopmentWorkflow::inspectBuild(const std::string& buildName) {
    QAEngineer& qa = std::get<QAEngineer>(components_);
    return qa.inspectBuild(buildName);
}

bool DevelopmentWorkflow::runPlaytest(const std::string& testerName) {
    Playtest& playtest = std::get<Playtest>(components_);
    return playtest.invitePlayers(testerName)
        && playtest.collectFeedback(1);
}

bool DevelopmentWorkflow::measurePerformance(int fps) {
    PerformanceTest& performance =
        std::get<PerformanceTest>(components_);
    return performance.measureFPS("Benchmark")
        && performance.findBottleneck(fps);
}

bool DevelopmentWorkflow::enablePlatform(const std::string& platformName) {
    Platform& platform = std::get<Platform>(components_);
    return platform.enablePlatform(platformName)
        && platform.verifyCompatibility(1);
}

bool DevelopmentWorkflow::publishStorePage(const std::string& title) {
    StorePage& store = std::get<StorePage>(components_);
    return store.publishMetadata(title)
        && store.scheduleListing(1);
}

bool DevelopmentWorkflow::addAsset(
    const std::string& assetName,
    int textureBudgetMb
) {
    Artist& artist = std::get<Artist>(components_);
    if (!artist.produceAsset(assetName)
        || !artist.optimizeTexture(textureBudgetMb)) {
        return false;
    }
    return true;
}

bool DevelopmentWorkflow::addDialogueLine(const std::string& dialogueLine) {
    return std::get<Writer>(components_)
        .writeDialogue(dialogueLine);
}

bool DevelopmentWorkflow::reviewNarrative() {
    Writer& writer = std::get<Writer>(components_);
    const int count = writer.dialogueCount();
    if (count <= 0) {
        return false;
    }
    return writer.reviewNarrative(count);
}

int DevelopmentWorkflow::assetCount() const noexcept {
    return std::get<Artist>(components_).assetCount();
}

int DevelopmentWorkflow::textureBudget() const noexcept {
    return std::get<Artist>(components_).textureBudget();
}

int DevelopmentWorkflow::dialogueCount() const noexcept {
    return std::get<Writer>(components_).dialogueCount();
}

bool DevelopmentWorkflow::narrativeReviewed() const noexcept {
    return std::get<Writer>(components_).narrativeReviewed();
}

bool DevelopmentWorkflow::removeAsset(const std::string& assetName) {
    return std::get<Artist>(components_).removeAsset(assetName);
}

bool DevelopmentWorkflow::setTextureBudget(int textureBudgetMb) {
    return std::get<Artist>(components_)
        .optimizeTexture(textureBudgetMb);
}

bool DevelopmentWorkflow::removeDialogueLine(
    const std::string& dialogueLine
) {
    return std::get<Writer>(components_)
        .removeDialogueLine(dialogueLine);
}

std::vector<std::string> DevelopmentWorkflow::getAssets() const {
    return std::get<Artist>(components_).getAssets();
}

std::vector<std::string>
DevelopmentWorkflow::getDialogueLines() const {
    return std::get<Writer>(components_).getDialogueLines();
}

