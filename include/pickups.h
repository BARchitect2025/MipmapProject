#ifndef PICKUP_MAP_H
#define PICKUP_MAP_H

#include "renderer.h"
#include "player.h"

enum class PickupType {
    COIN,
    CHEST
};

enum class ChestItem {
    COIN,
    HEAL,
    BLUEPRINT
};

struct PickupMap {
    struct Pickup {
        Rect draw_rect;
        Box collider;

        PickupType type;

        ChestItem chest_item = ChestItem::COIN;
        int amount = 0;
    };

    std::vector<Pickup> pickups;

    void draw(
        const Renderer &renderer,
        const Camera &cam
    ) const;
    void checkPickupCollision(Player &player, bool pressing_w);
};

#endif