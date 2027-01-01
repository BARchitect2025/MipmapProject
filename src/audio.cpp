#include "SDL3/SDL_audio.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_log.h"
#include "SDL3_mixer/SDL_mixer.h"

#include "audio.h"
#include "resource.h"

void AudioPlayer::destroy() {
    for (auto &[key, audio]: sounds) {
        if (audio) MIX_DestroyAudio(audio);
    }

    if (song_track) MIX_DestroyTrack(song_track);
    if (mixer) MIX_DestroyMixer(mixer);

    MIX_Quit();
}

bool AudioPlayer::init() {
    // Init mixer
    if (!MIX_Init()) {
        SDL_Log("SDL Mixer could not initialize: %s", SDL_GetError());
        return false;
    }

    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (!mixer) {
        SDL_Log("Failed to create audio mixer: %s", SDL_GetError());
        return false;
    }

    song_track = MIX_CreateTrack(mixer);
    if (!song_track) {
        SDL_Log("Failed to create song track: %s", SDL_GetError());
        return false;
    }

    return true;
}

bool AudioPlayer::loadSound(std::string audio_path, std::string audio_name) {
    sounds[audio_name] = MIX_LoadAudio(mixer, get_resource_path(audio_path).string().c_str(), true);
    if (!sounds[audio_name]) {
        SDL_Log("Failed to load audio file: %s", SDL_GetError());
        return false;
    }

    return true;
}

void AudioPlayer::playSound(std::string audio_name) {
    if (!MIX_PlayAudio(mixer, sounds[audio_name])) {
        SDL_Log("Could not play sound \"%s\": %s", audio_name.c_str(), SDL_GetError());
    }
}

void AudioPlayer::unloadSound(std::string audio_name) {
    if (sounds.contains(audio_name)) {
        MIX_DestroyAudio(sounds[audio_name]);
        sounds.erase(audio_name);
    } else {
        SDL_Log("Could not unload audio \"%s\" as it was never loaded.", audio_name.c_str());
    }
}