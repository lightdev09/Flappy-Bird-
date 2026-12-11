#pragma once

#include <tinygl/tinygl.hpp>

class Bird : public TinyGl::Rectangle {
public:
    float velocity{};
    Bird() : TinyGl::Rectangle({100.0f, 250.0f}, 50, 50, TinyGl::Color::Yellow) {}
    void update(float dt);
    glm::vec2 getPosition() const{return position;};
};
