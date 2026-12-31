#ifndef LEVEL_H
#define LEVEL_H

#include <string>

#include "audio.h"
#include "collisions.h"
#include "tilemap.h"
#include "pickups.h"

struct Level {
    CollisionMap collision_map;
    PickupMap pickup_map;
    TileMap tilemap;
};

// Forward declaration
class Engine;

Level loadLevel(const std::string &file_name, Engine &engine, AudioPlayer &audio_player);

#endif
