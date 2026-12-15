#include "plancollider.h"

PlanCollider::PlanCollider(Vec2 p, Vec2 n)
    : p(p), n(n)
{
    // Vec2 d = {};
    // d.x = this->leftUpCorner.x - this->rightUpCorner.x;
    // d.y = this->leftUpCorner.y - this->rightUpCorner.y;

    // this->n = {d.y, - d.x};





}


StaticConstraint PlanCollider::checkContact(const Particle& particle){

}
