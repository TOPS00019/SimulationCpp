#ifndef PLANCOLLIDER_H
#define PLANCOLLIDER_H
#include "mycollider.h"


class PlanCollider : public MyCollider
{
public:
    PlanCollider(Vec2 p, Vec2 n);
    StaticConstraint checkContact(const Particle& particle);



private:
    // Vec2 leftUpCorner;
    // Vec2 rightUpCorner;
    // Vec2 leftDownCorner;
    // Vec2 rightDownCorner;
    Vec2 p;
    Vec2 n;
};

#endif // PLANCOLLIDER_H
