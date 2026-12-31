#ifndef AUDIO_H
#define AUDIO_H

#include <string>
#include <unordered_map>

#include "SDL3/SDL_iostream.h"
#include "SDL3_mixer/SDL_mixer.h"

class AudioPlayer {
public:
    void destroy();

    bool init();

    bool loadSound(std::string audio_path, std::string audio_name);
    void playSound(std::string audio_name);

    bool loadSong(std::string song_path, std::string song_name);
    bool playSong(std::string song_name);
    
    void unloadSound(std::string audio_name);
private:
    MIX_Mixer *mixer;

    std::unordered_map<std::string, MIX_Audio*> sounds;

    MIX_Track *song_track;
    std::unordered_map<std::string, std::string> songs;
};

#endif