#include "GameScene/GameScene.h"
#include <utility>
GameScene::GameScene(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool GameScene::loadScene(const std::string& value) {
    if (value.empty() || loaded_) return false;
    name_ = value;
    loaded_ = true;
    return true;
}
bool GameScene::unloadScene(int amount) {
    if (amount != 1 || !loaded_ || unloaded_) return false;
    unloaded_ = true;
    active_ = false;
    return true;
}
bool GameScene::sceneLoaded() const noexcept { return loaded_; }
bool GameScene::sceneUnloaded() const noexcept { return unloaded_; }
bool GameScene::validate() const { return id_ >= 0 && !name_.empty(); }
int GameScene::getId() const noexcept { return id_; }
const std::string& GameScene::getName() const noexcept { return name_; }
bool GameScene::isActive() const noexcept { return active_; }
