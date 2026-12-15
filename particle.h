#ifndef PARTICLE_H
#define PARTICLE_H

#include <cmath>

struct Vec2{
    double x;
    double y;
    double norm(){
        return std::pow(x*x + y*y, 1/2);
    }
    Vec2* sum(const Vec2* other){
        this->x += other->x;
        this->y += other->y;
        return this;
    }
};

class Particle
{
public:
    Particle();
    Particle(Vec2 position, Vec2 velocity);
    ~Particle();

    Vec2 pos;
    Vec2 velocity;
    float radius;
    float mass;


};

#endif // PARTICLE_H
