#ifndef PARTICLE_H
#define PARTICLE_H

#include <cmath>
#include <vector>

class ParticleCollisionConstraint;


struct Vec2{
    double x;
    double y;
    double norm() const {
        return std::sqrt(x*x + y*y);
    }
    Vec2 operator+(const Vec2& other) const{
        Vec2 tmp = {};
        tmp.x = this->x + other.x;
        tmp.y = this->y + other.y;
        return tmp;
    }
    Vec2 operator-(const Vec2& other) const{
        Vec2 tmp = {};
        tmp.x = this->x - other.x;
        tmp.y = this->y - other.y;
        return tmp;
    }

    Vec2 operator*(const double l) const{
        Vec2 tmp = {};
        tmp.x = this->x * l;
        tmp.y = this->y * l;
        return tmp;
    }
    double operator*(const Vec2& other) const{
        return this->x*other.x + this->y*other.y;
    }

    Vec2 toGlobal(){
        Vec2 tmp = {};
        tmp.x = this->x;
        tmp.y = -this->y;
        return tmp;
    }

};

class Particle
{
public:
    Particle();
    Particle(Vec2 position, Vec2 velocity);
    ~Particle();
    void limitSpeed(double maxSpeed);

    std::vector<int> links;
    Vec2 pos;
    Vec2 velocity;
    float radius;
    float mass;



};

#endif // PARTICLE_H
