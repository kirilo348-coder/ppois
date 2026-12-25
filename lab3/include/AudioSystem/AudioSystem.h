#pragma once

#include <string>
#include <vector>

class AudioSystem {
public:
    AudioSystem(int id = 0, std::string name = "AudioSystem");
    bool playTrack(const std::string& value);
    bool adjustMix(int amount);
    int trackCount() const noexcept;
    bool mixAdjusted() const noexcept;
    bool validate() const;
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    bool isActive() const noexcept;

private:
    int id_;
    std::string name_;
    bool active_{false};
    std::vector<std::string> tracks_;
    bool mixAdjusted_{false};
};
