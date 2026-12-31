#include "plancollider.h"
#include <stdio.h>


PlanCollider::PlanCollider()
    : p(Vec2 {0,0}), n(Vec2 {0,0})
{





}

PlanCollider::PlanCollider(Vec2 p, Vec2 n)
    : p(p), n(n)
{
    // Vec2 d = {};
    // d.x = this->leftUpCorner.x - this->rightUpCorner.x;
    // d.y = this->leftUpCorner.y - this->rightUpCorner.y;

    // this->n = {d.y, - d.x};





}


void PlanCollider::checkContact(Particle& particle){
    double check;
    double e = 0.8;
    check = (particle.pos - this->p)*this->n - particle.radius;
    double C;
    if(check < 0){
        printf("contact detected\n");
        double dt = 0.016f;
        Vec2 delta;

        Vec2 Qc = particle.pos-(this->n*((particle.pos-this->p)*this->n));
        // Vec2 t = particle.pos-this->p;
        C = (particle.pos-Qc)*this->n - particle.radius;
        delta = this->n*(-C);

        particle.pos = particle.pos + delta;
        //printf("goes to %f, %f\n", particle.pos.x, particle.pos.y);
        particle.velocity = particle.velocity - this->n*(1+e)*(particle.velocity * this->n);
    }



}
