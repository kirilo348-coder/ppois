#include "Renderer/Renderer.h"
#include <utility>
Renderer::Renderer(int id, std::string name) : id_(id), name_(std::move(name)) {}
bool Renderer::renderFrame(const std::string& value) {
    if (value.empty()) return false;
    name_ = value;
    frameRendered_ = true;
    return true;
}
bool Renderer::configurePipeline(int amount) {
    if (amount != 1 || !frameRendered_) return false;
    pipelineConfigured_ = true;
    active_ = true;
    return true;
}
bool Renderer::frameRendered() const noexcept { return frameRendered_; }
bool Renderer::pipelineConfigured() const noexcept { return pipelineConfigured_; }
bool Renderer::validate() const { return id_ >= 0 && !name_.empty(); }
int Renderer::getId() const noexcept { return id_; }
const std::string& Renderer::getName() const noexcept { return name_; }
bool Renderer::isActive() const noexcept { return active_; }
