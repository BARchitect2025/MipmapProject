#ifndef COLLISIONS_H
#define COLLISIONS_H

#include <vector>

#include "SDL3/SDL_stdinc.h"
#include "glm/ext/vector_float2.hpp"

enum CollisionFlags : Uint8 {
    COLLIDE_NONE = 0,
    COLLIDE_TOP = 1,
    COLLIDE_BOTTOM = 2,
    COLLIDE_LEFT = 4,
    COLLIDE_RIGHT = 8
};

struct Box {
    float x, y, w, h;
};

class CollisionMap {
public:
    Uint8 collideX(Box& collider, glm::vec2 &vel) const;
    Uint8 collideY(Box& collider, glm::vec2 &vel) const;

    void addCollider(float x, float y, float w, float h);
    void addCollider(const Box &b);
private:
    std::vector<Box> boxes;
    bool overlaps(const Box& a, const Box& b) const;
};

bool collidePoint(const Box &b, float x, float y);
bool collidePoint(const Box &b, glm::vec2 point);

#endif
