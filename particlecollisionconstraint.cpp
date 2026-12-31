#include "particlecollisionconstraint.h"

ParticleCollisionConstraint::ParticleCollisionConstraint(Particle* P1,Particle* P2)
    : A(P1), B(P2)
{

}




void ParticleCollisionConstraint::resolve(){
    double deltaT = 0.016f;
    double e = 0.8;
    Vec2 Xji = A->pos - B->pos;
    double C = Xji.norm() - (A->radius + B->radius);
    double sigmaI = ((1/A->mass)/((1/A->mass) + (1/B->mass)))*C;
    double sigmaJ = ((1/B->mass)/((1/A->mass) + (1/B->mass)))*C;
    Vec2 n = (A->pos - B->pos)*(1/(A->pos - B->pos).norm());
    Vec2 V = A->velocity - B->velocity;
    double Vn = V*n;

    if(C < 0){
        Vec2 deltaI = Xji*(-sigmaI/Xji.norm());
        Vec2 deltaJ = Xji*(sigmaJ/Xji.norm());
        A->pos = A->pos + deltaI;
        B->pos = B->pos + deltaJ;
        A->velocity = A->velocity + deltaI*(1/deltaT);
        B->velocity = B->velocity + deltaJ*(1/deltaT);
    }

    if(Vn < 0){
        double j = - (1+e)*Vn/((1/A->mass) + (1/B->mass));
        A->velocity = A->velocity + n*(j/A->mass);
        B->velocity = B->velocity - n*(j/B->mass);
    }
}
