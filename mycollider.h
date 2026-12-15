#ifndef MYCOLLIDER_H
#define MYCOLLIDER_H


#include "particle.h"
#include "staticconstraint.h"


class MyCollider
{
public:
    MyCollider();
    StaticConstraint checkContact(const Particle& particle);
};

#endif // MYCOLLIDER_H
