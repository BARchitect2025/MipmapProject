#include "collisions.h"
#include "SDL3/SDL_stdinc.h"

bool CollisionMap::overlaps(const Box &a, const Box &b) const {
    return (a.x < b.x + b.w &&
            a.x + a.w > b.x &&
            a.y < b.y + b.h &&
            a.y + a.h > b.y
        );
}

Uint8 CollisionMap::collideX(Box &collider, float vx) const {
    Uint8 flags = COLLIDE_NONE;

    for (const Box& b : boxes) {
        if (overlaps(collider, b)) {
            if (vx > 0.0f) {
                collider.x = b.x - collider.w;
                flags |= COLLIDE_RIGHT;
            } else if (vx < 0.0f) {
                collider.x = b.x + b.w;
                flags |= COLLIDE_LEFT;
            }
        }
    }
    return flags;
}

Uint8 CollisionMap::collideY(Box &collider, float vy) const {
    Uint8 flags = COLLIDE_NONE;

    for (const Box& b : boxes) {
        if (overlaps(collider, b)) {
            if (vy > 0.0f) {
                collider.y = b.y - collider.h;
                flags |= COLLIDE_TOP;
            } else if (vy < 0.0f) {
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