#define MINIAUDIO_IMPLEMENTATION
#include "AudioManager.h"
#include <algorithm>
#include <iostream>

AudioManager::AudioManager() {
    const ma_result result = ma_engine_init(nullptr, &engine);
    initialized = result == MA_SUCCESS;
    setSoundVolume(soundVolume);
}

void AudioManager::play_sound(const char* path) {
    const ma_result result = ma_engine_play_sound(&engine, path, nullptr);
    if (result != MA_SUCCESS) {
        std::cerr << "Could not play sound: " << path << " (" << result << ")\n";
    }
}

void AudioManager::setSoundOn() {
    soundOn = true;
}

void AudioManager::setSoundOff() {
    soundOn = false;
}

void AudioManager::setMusicOn() {
    musicOn = true;
}

void AudioManager::setMusicOff() {
    musicOn = false;
}

void AudioManager::setSoundVolume(int x) {
    soundVolume = std::clamp(x, 0, 100);
    if (initialized) ma_engine_set_volume(&engine, soundVolume / 100.0f);
}

void AudioManager::setMusicVolume(int x) {
    musicVolume = std::clamp(x, 0, 100);
}

void AudioManager::updateMusic(bool cutscenePlaying) {
    backgroundMusic.update(cutscenePlaying, musicOn, musicVolume);
}

void AudioManager::nextTrack() {
    backgroundMusic.nextTrack();
}

void AudioManager::shutdown() {
    ma_engine_uninit(&engine);
}
