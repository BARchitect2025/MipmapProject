#ifndef LEVEL_H
#define LEVEL_H

#include <vector>
#include <string>

#include "collisions.h"
#include "renderer.h"

struct Level {
    CollisionMap collision_map;
    std::vector<Rect> draw_data;
};

struct LevelData {
    std::vector<Box> colliders;
    std::vector<Rect> draw_data;
};

Level loadLevel(const std::string &file_name);

#endif
