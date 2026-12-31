#include "particlelinkconstraint.h"
#include <math.h>

ParticleLinkConstraint::ParticleLinkConstraint(std::vector<Particle*> linked, int N)
    : linkedParticles(linked), n(N)
{

}



void ParticleLinkConstraint::resolve(){
    double deltaT = 0.016f;
    double nbParticles = linkedParticles.size();
    for(int i=0; i<nbParticles ; i++){
        Particle* A = linkedParticles[i];
        for(int j=0 ; j<i ; j++){
            Particle* B = linkedParticles[j];
            double L = 25;
            double gamma = 0.3;
            double beta = 1 - std::pow((1-gamma), 1/n);
            Vec2 Xji = A->pos - B->pos;
            double C = Xji.norm() - L;
            double invA = 1/A->mass;
            double invB = 1/B->mass;
            Vec2 deltaI = Xji * (-invA*beta*C/((invA + invB)*Xji.norm()));
            Vec2 deltaJ = Xji * (invB*beta*C/((invA + invB)*Xji.norm()));

            if(C != 0){
                A->pos = A->pos + deltaI;
                B->pos = B->pos + deltaJ;
                A->velocity = A->velocity + deltaI*(1/deltaT);
                B->velocity = B->velocity + deltaJ*(1/deltaT);
            }
        }
    }




}



