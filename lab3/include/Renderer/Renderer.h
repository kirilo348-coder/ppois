#pragma once

#include <string>

class Renderer {
public:
    Renderer(int id = 0, std::string name = "Renderer");
    bool renderFrame(const std::string& value);
    bool configurePipeline(int amount);
    bool frameRendered() const noexcept;
    bool pipelineConfigured() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    bool frameRendered_{false};
    bool pipelineConfigured_{false};
};
