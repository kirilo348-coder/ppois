#pragma once

#include <string>
#include <vector>

class SoundDesigner {
public:
    SoundDesigner(int id = 0, std::string name = "SoundDesigner");
    bool mixSoundtrack(const std::string& value);
    bool exportAudio(int amount);
    int trackCount() const noexcept;
    bool audioExported() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> tracks_;
    bool exported_{false};
};
