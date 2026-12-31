#include "context.h"
#include "particlecollisionconstraint.h"
#include "particlelinkconstraint.h"
#include <QPainter>
#include <QMouseEvent>



void Context::createRectangle(Vec2 p1, Vec2 p2, Vec2 p3, Vec2 p4){
    this->rectangleColliders.push_back(RectangleCollider(p1,p2,p3,p4));
}



Context::Context()

{
    Vec2 p1 = {0,0};
    Vec2 p2 = {10,0};
    Vec2 p3 = {0,550};
    Vec2 p4 = {10,550};
    this->createRectangle(p1, p2, p3, p4);
    p1 = {700,0};
    p2 = {710,0};
    p3 = {700,550};
    p4 = {710,550};
    this->createRectangle(p1, p2, p3, p4);
    p1 = {0,0};
    p2 = {710,0};
    p3 = {0,10};
    p4 = {710,10};
    this->createRectangle(p1, p2, p3, p4);
    p1 = {0,550};
    p2 = {710,550};
    p3 = {0,560};
    p4 = {710,560};
    this->createRectangle(p1, p2, p3, p4);
    p1 = {10,200};
    p2 = {500,550};
    p3 = {0,200};
    p4 = {500,560};
    this->createRectangle(p1, p2, p3, p4);

}




Context::~Context(){
    // for(int i=0; i<this->nbParticles; i++){
    //     delete(this->particles[i]);
    // }
}


void Context::createParticle(Vec2 pos){
        this->particles.push_back(Particle(pos, Vec2{0,0}));
}

void Context::createLinkedParticles(int n, Vec2 pos){
    double nbParticles = this->particles.size();
    for(int i=0; i<n ; i++){
        this->createParticle(pos + Vec2{(double)20*(i),(double) 20*(i)});
        for(int j=0 ; j<n ; j++){
            if(i !=j){
                this->particles.back().links.push_back(nbParticles + j);
            }
        }
    }

}



void Context::applyGravity(float dt){
    Vec2 g = {0.0,10.0};
    double nbParticles = this->particles.size();
    for(int i=0; i<nbParticles; i++){
        this->particles[i].velocity.y += dt * g.y;
        this->particles[i].pos.y += dt * this->particles[i].velocity.y;
    }
}



void Context::updatePhysicalSystem(){
    double dt = 0.016f;
    this->applyGravity(dt);
    double nbParticles = this->particles.size();
    double nbPlans = this->rectangleColliders.size();
    for(int i=0; i<nbPlans; i++){
        for(int j=0; j<nbParticles; j++){
            this->rectangleColliders[i].checkContact(this->particles[j]);
        }
    }
    this->checkCollisions();
    for(int i=0; i<nbParticles; i++){
        this->particles[i].pos = this->particles[i].pos + this->particles[i].velocity*dt;
        this->particles[i].limitSpeed(200);
    }

}

double distance(Vec2 p1, Vec2 p2){
    return (p1-p2).norm();
}

void Context::checkCollisions(){
    int nbParticles = this->particles.size();
    double nbIterations = 1;
    std::vector<std::vector<Particle*>> linkedParticles;
    std::vector<bool> checkedParticle(nbParticles, false);
    for(int i=0; i<nbParticles ; i++){
        if(checkedParticle[i] == false){
            std::vector<Particle*> linkedTo;
            checkedParticle[i] = true;
            linkedTo.push_back(&this->particles[i]);
            for(int p : this->particles[i].links){
                linkedTo.push_back(&this->particles[p]);
                checkedParticle[p] = true;
            }
            linkedParticles.push_back(linkedTo);

        }

    }
    for(int k=0; k<nbIterations; k++){
        for(int i=0; i<nbParticles; i++){
            for(int j=0; j<i; j++){
                if(distance(this->particles[i].pos, this->particles[j].pos) <= (this->particles[i].radius + this->particles[j].radius)){
                    // printf("collision detected\n");
                    ParticleCollisionConstraint constraint = ParticleCollisionConstraint(&this->particles[i], &this->particles[j]);
                    constraint.resolve();


                }
            }

        }

        for(auto link : linkedParticles){
            if(link.size() >= 2){
                ParticleLinkConstraint linkConstraint = ParticleLinkConstraint(link , nbIterations);
                printf("linked to : %d\n", (int)link.size());
                linkConstraint.resolve();
            }

        }


    }
}









