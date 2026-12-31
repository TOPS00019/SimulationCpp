#ifndef PARTICLELINKCONSTRAINT_H
#define PARTICLELINKCONSTRAINT_H

#include "staticconstraint.h"
#include "particle.h"
#include <vector>


class ParticleLinkConstraint : public StaticConstraint
{
public:
    ParticleLinkConstraint(std::vector<Particle*> linked, int N);
    void resolve();


private:

    std::vector<Particle*> linkedParticles;
    int n;
};

#endif // PARTICLELINKCONSTRAINT_H
