#include "SDL3/SDL_log.h"

#include "pickups.h"
#include "collisions.h"
#include "player.h"

void PickupMap::draw(
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) const {
    for (const PickupMap::Pickup &pickup: pickups) {
        drawQuad(pickup.draw_rect, vertex_batches, indices, cam);
    }
}

void PickupMap::checkPickupCollision(Player &player, bool pressing_w) {
    for (int i = pickups.size() - 1; i >= 0; i--) {
        const PickupMap::Pickup &pickup = pickups[i];

        if (overlaps(pickup.collider, player.collider)) {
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