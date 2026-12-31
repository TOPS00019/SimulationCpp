#ifndef RECTANGLECOLLIDER_H
#define RECTANGLECOLLIDER_H

#include "plancollider.h"

class RectangleCollider : public MyCollider
{
public:
    RectangleCollider(Vec2 lUpCorner,
                      Vec2 rUpCorner,
                      Vec2 lDownCorner,
                      Vec2 rDownCorner);
    void checkContact(Particle& particle);

    Vec2 corners[4];
    PlanCollider colliders[4];
    Vec2 normals[4];

};

#endif // RECTANGLECOLLIDER_H
