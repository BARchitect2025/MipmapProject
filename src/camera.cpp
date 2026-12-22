#include "camera.h"

void Camera::update(Player &player, double delta) {
    pos.x -= 5.0 * (pos.x - player.collider.x) * delta;
    pos.y -= 5.0 * (pos.y - player.collider.y) * delta;
}
