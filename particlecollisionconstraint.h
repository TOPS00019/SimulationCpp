#ifndef PARTICLECOLLISIONCONSTRAINT_H
#define PARTICLECOLLISIONCONSTRAINT_H

#include "staticconstraint.h"
#include "particle.h"


class ParticleCollisionConstraint : public StaticConstraint
{
public:
    ParticleCollisionConstraint(Particle* P1,Particle* P2);
    void resolve();


private:
    Particle* A;
    Particle* B;
};

#endif // PARTICLECOLLISIONCONSTRAINT_H
