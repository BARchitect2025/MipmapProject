#ifndef PLAYER_H
#define PLAYER_H

#include "collisions.h"

struct Player {
    Box collider;

    glm::vec2 velocity;

    int coins;
    int health;
};

#endif