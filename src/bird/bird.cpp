#include "bird.hpp"

void Bird::update(float dt) {
    velocity += 980.0f * dt;
    position.y += velocity * dt;
}