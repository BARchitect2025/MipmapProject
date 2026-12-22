#ifndef CAMERA_H
#define CAMERA_H

#include "glm/ext/vector_float2.hpp"
#include "player.h"

struct Camera {
    glm::vec2 pos;

    void update(Player &player, double delta);
};

#endif
