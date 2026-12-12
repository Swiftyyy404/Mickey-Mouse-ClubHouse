#pragma once

#include <miniaudio.h>
#include "BackgroundMusic.h"

class AudioManager {
  private:
    ma_engine engine{};
    bool initialized = false;
    BackgroundMusic backgroundMusic;


  public:
    bool soundOn = true, musicOn = true;
    int soundVolume = 100;
    int musicVolume = 100;

    AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void play_sound(const char* path);

    void setSoundVolume(int x);  // levels go from 0 to 100
    void setMusicVolume(int x);
    void updateMusic(bool cutscenePlaying);
    void nextTrack();
    
    void setSoundOn();
    void setMusicOn();

    void setSoundOff();
    void setMusicOff();

    void shutdown();
};
