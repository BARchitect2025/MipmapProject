#ifndef PICKUP_MAP_H
#define PICKUP_MAP_H

#include <string>

#include "audio.h"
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

        std::string pickup_sound;
    };

    std::vector<Pickup> pickups;

    void draw(
        Renderer &renderer,
        const Camera &cam
    ) const;
    
    void checkPickupCollision(Player &player, bool pressing_w, AudioPlayer &audio_player);
};

#endif