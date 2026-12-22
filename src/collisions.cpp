#include "collisions.h"
#include "SDL3/SDL_stdinc.h"
#include "glm/ext/vector_float2.hpp"

bool CollisionMap::overlaps(const Box &a, const Box &b) const {
    return (a.x < b.x + b.w &&
            a.x + a.w > b.x &&
            a.y < b.y + b.h &&
            a.y + a.h > b.y
        );
}

Uint8 CollisionMap::collideX(Box &collider, glm::vec2 &vel) const {
    Uint8 flags = COLLIDE_NONE;

    for (const Box& b : boxes) {
        if (overlaps(collider, b)) {
            if (vel.x > 0.0f) {
                collider.x = b.x - collider.w;
                flags |= COLLIDE_RIGHT;
            } else if (vel.x < 0.0f) {
                collider.x = b.x + b.w;
                flags |= COLLIDE_LEFT;
            }
        }
    }
    return flags;
}

Uint8 CollisionMap::collideY(Box &collider, glm::vec2 &vel) const {
    Uint8 flags = COLLIDE_NONE;

    for (const Box& b : boxes) {
        if (overlaps(collider, b)) {
            if (vel.y > 0.0f) {
                collider.y = b.y - collider.h;
                flags |= COLLIDE_TOP;
            } else if (vel.y < 0.0f) {
                collider.y = b.y + b.h;
                flags |= COLLIDE_BOTTOM;
            }
        }
    }
    return flags;
}

void CollisionMap::addCollider(const Box &b) {
    boxes.push_back(b);
}

void CollisionMap::addCollider(float x, float y, float w, float h) {
    boxes.push_back({x, y, w, h});
}

bool collidePoint(const Box &b, glm::vec2 point) {
    return (point.x >= b.x && point.x <= b.x + b.w && point.y >= b.y && point.y <= b.y + b.h);
}

bool collidePoint(const Box &b, float x, float y) {
    return (x >= b.x && x <= b.x + b.w && y >= b.y && y <= b.y + b.h);
}
