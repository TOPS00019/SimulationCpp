#ifndef CONTEXT_H
#define CONTEXT_H


#include "spherecollider.h"
#include "rectanglecollider.h"
#include <vector>

#include <QOpenGLWidget>
#include <QTimer>

class Context
{
public:
    Context();
    ~Context();


    void updatePhysicalSystem();
    void createParticle(Vec2 pos);
    void createRectangle(Vec2 p1, Vec2 p2, Vec2 p3, Vec2 p4);
    void createLinkedParticles(int n, Vec2 pos);


    std::vector<Particle> particles;

    std::vector<SphereCollider> sphereColliders;
    std::vector<RectangleCollider> rectangleColliders;


private:
    void applyExternalForce(float dt);
    void applyGravity(float dt);
    void dampVelocities(float dt);
    void updateExpectedPosition(float dt);
    void updateVelocityAndPosition(float dt);
    void checkCollisions();


    QTimer time;
};

#endif // CONTEXT_H
