#include "particle.h"

#include <stdio.h>

Particle::Particle()
    : pos(Vec2{0,0}), velocity(Vec2{0,0}), radius(10.0), mass(10000.0)
{

}


Particle::Particle(Vec2 position, Vec2 velocity)
    : pos(position), velocity(velocity), radius(10.0), mass(10000.0)
{
}


Particle::~Particle(){

    printf("dead\n");

}


void Particle::limitSpeed(double maxSpeed){
    if(this->velocity.norm() > maxSpeed){
        this->velocity = this->velocity * (maxSpeed / this->velocity.norm());
    }
}
