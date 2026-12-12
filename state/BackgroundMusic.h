#pragma once

#include <miniaudio.h>

class BackgroundMusic {
    ma_engine engine{};
    ma_sound track{};
    bool attempted = false;
    bool engineReady = false;
    bool trackReady = false;
    int currentTrack = 0;
    bool trackNeedsLoading = true;

    void loadTrack();

public:
    BackgroundMusic() = default;
    ~BackgroundMusic();
    BackgroundMusic(const BackgroundMusic&) = delete;
    BackgroundMusic& operator=(const BackgroundMusic&) = delete;

    void update(bool cutscenePlaying, bool musicOn, int volume);
    void nextTrack();
};
