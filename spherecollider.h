#ifndef SPHERECOLLIDER_H
#define SPHERECOLLIDER_H

#include "mycollider.h"


class SphereCollider : public MyCollider
{
public:
    SphereCollider(Vec2 position, double r);
    StaticConstraint checkContact(const Particle& particle);

private:
    Vec2 pos;
    double radius;
};

#endif // SPHERECOLLIDER_H
