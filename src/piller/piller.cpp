#include "piller.h"

void Piller::update(float dt)
{
    position.x -= m_step*dt;
}

void Piller::getGeometry(Geometry& geometry) const
{
    TinyGl::Rectangle::getGeometry(geometry);
    if (!m_flipVertically) {
        return;
    }

    for (auto& vertex : geometry.vertecies) {
        vertex.tex_cord.y = 1.0f - vertex.tex_cord.y;
    }
}