#pragma once 
#include "tinygl/color.hpp"
#include "tinygl/shapes.hpp"
class Piller : public TinyGl::Rectangle
{
    int m_step{100};
    bool m_flipVertically{};
    public:
    Piller(int x, int y, int h, bool flipVertically = false): TinyGl::Rectangle({x,y}, 64, h, TinyGl::Color::White),m_flipVertically(flipVertically) {}
    void update(float dt);
    void setStep(int step){m_step = step;}
    glm::vec2 getPosition()const {return {position};}
    int getWidth()const{return width;};
    void getGeometry(Geometry& geometry) const override;
};