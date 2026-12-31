#include "spherecollider.h"

SphereCollider::SphereCollider(Vec2 position, double r)
    : pos(position), radius(r)
{
}
void SphereCollider::checkContact(const Particle &particle){
    Vec2 dist = particle.pos - this->pos;
    float norm_dist = dist.norm();
    float sdf = norm_dist - particle.radius;
    if (sdf < radius){
    Vec2 constraint = dist * (1/norm_dist);
    Vec2 closest_point = particle.pos - (constraint*sdf);
    }
}
