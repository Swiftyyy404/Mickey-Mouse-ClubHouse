#include "BackgroundMusic.h"

#include <algorithm>
#include <iostream>

namespace {
constexpr const char* tracks[] = {
    "sounds/Background Sound1.mp3",
    "sounds/Background Sound2.mp3",
    "sounds/Background Sound3.mp3",
    "sounds/Background Sound4.mp3",
    "sounds/Background Sound5.mp3",
};
constexpr int trackCount = sizeof(tracks) / sizeof(tracks[0]);
}

BackgroundMusic::~BackgroundMusic() {
    if (trackReady) ma_sound_uninit(&track);
    if (engineReady) ma_engine_uninit(&engine);
}

void BackgroundMusic::nextTrack() {
    currentTrack = (currentTrack + 1) % trackCount;
    trackNeedsLoading = true;
}

void BackgroundMusic::loadTrack() {
    if (trackReady) ma_sound_uninit(&track);
    trackReady = false;
    trackNeedsLoading = false;
    const ma_result result = ma_sound_init_from_file(&engine, tracks[currentTrack],
        MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION,
        nullptr, nullptr, &track);
    trackReady = result == MA_SUCCESS;
    if (!trackReady) {
        std::cerr << "Could not load background music: " << tracks[currentTrack]
                  << " (" << result << ").\n";
    }
}

void BackgroundMusic::update(bool cutscenePlaying, bool musicOn, int volume) {
    // Stop without seeking so the current track resumes after the cutscene.
    if (cutscenePlaying) {
        if (trackReady && ma_sound_is_playing(&track)) ma_sound_stop(&track);
        return;
    }

    if (musicOn && !attempted) {
        attempted = true;
        ma_result result = ma_engine_init(nullptr, &engine);
        engineReady = result == MA_SUCCESS;
        if (!engineReady) {
            std::cerr << "Could not initialize background music (" << result << ").\n";
            return;
        }
    }

    if (!engineReady) return;
    if (trackReady && !trackNeedsLoading && ma_sound_at_end(&track)) nextTrack();
    if (trackNeedsLoading) loadTrack();
    if (!trackReady) return;
    ma_sound_set_volume(&track, std::clamp(volume, 0, 100) / 100.0f);
    if (musicOn && !ma_sound_is_playing(&track)) {
        ma_sound_start(&track);
    } else if (!musicOn && ma_sound_is_playing(&track)) {
        ma_sound_stop(&track);
    }
}
