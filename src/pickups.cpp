#include "SDL3/SDL_log.h"

#include "audio.h"
#include "renderer.h"
#include "pickups.h"
#include "collisions.h"
#include "player.h"

void PickupMap::draw(
    Renderer &renderer,
    const Camera &cam
) const {
    for (int i = 0; i < pickups.size(); i++) {
        renderer.drawQuad(pickups[i].draw_rect, cam);
    }
}

void PickupMap::checkPickupCollision(Player &player, bool pressing_w, AudioPlayer &audio_player) {
    for (int i = pickups.size() - 1; i >= 0; i--) {
        const PickupMap::Pickup &pickup = pickups[i];

        if (overlaps(pickup.collider, player.collider)) {
            audio_player.playSound(pickup.pickup_sound);
            switch (pickup.type) {
                case PickupType::COIN: {
                    player.coins += pickup.amount;
                    pickups.erase(pickups.begin() + i);
                    break;
                }
                case PickupType::CHEST: {
                    if (pressing_w) {
                        switch (pickup.chest_item) {
                            case ChestItem::COIN: {
                                player.coins += pickup.amount;
                                break;
                            }
                            case ChestItem::HEAL: {
                                player.health += pickup.amount;
                                break;
                            }
                            case ChestItem::BLUEPRINT: {
                                SDL_Log("BLUEPRINTS NOT YET IMPLEMENTED!!!");
                            }
                        }

                        pickups.erase(pickups.begin() + i);
                    }
                    break;
                }
            }
        }
    }
}