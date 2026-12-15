#include "plancollider.h"

PlanCollider::PlanCollider(Vec2 p, Vec2 n)
    : p(p), n(n)
{
    // Vec2 d = {};
    // d.x = this->leftUpCorner.x - this->rightUpCorner.x;
    // d.y = this->leftUpCorner.y - this->rightUpCorner.y;

    // this->n = {d.y, - d.x};





}


auto PlanCollider::checkContact(Particle& particle){
    double C;
    double dt = 0.016f;
    Vec2 delta;
    Vec2 Qc = particle.pos-(this->n*((particle.pos+this->p)*this->n));
    // Vec2 t = particle.pos-this->p;
    C = (particle.pos-Qc)*this->n - particle.radius;
    delta = this->n*(-C);

    particle.pos = particle.pos + delta;
    particle.velocity = delta*dt;


}
