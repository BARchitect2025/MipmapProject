#ifndef LEVEL_H
#define LEVEL_H

#include <string>

#include "collisions.h"
#include "tilemap.h"
#include "pickups.h"

struct Level {
    CollisionMap collision_map;
    PickupMap pickup_map;
    TileMap tilemap;
};

Level loadLevel(const std::string &file_name);

#endif
