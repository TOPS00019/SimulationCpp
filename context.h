#ifndef CONTEXT_H
#define CONTEXT_H

#include "particle.h"
#include "spherecollider.h"
#include "plancollider.h"

#include <QOpenGLWidget>
#include <QTimer>

class Context
{
public:
    Context();
    ~Context();


    void updatePhysicalSystem();
    void createParticle(Vec2 pos);
    int nbParticles = 0;
    Particle* particles[100];
    SphereCollider* sphereColliders[10];
    PlanCollider* planColliders[10];


private:
    void applyExternalForce(float dt);
    void applyGravity(float dt);
    void dampVelocities(float dt);
    void updateExpectedPosition(float dt);
    void updateVelocityAndPosition(float dt);
    void checkContacts();


    QTimer time;
};

#endif // CONTEXT_H
