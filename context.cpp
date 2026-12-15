#include "context.h"

#include <QPainter>
#include <QMouseEvent>



Context::Context()

{

}


Context::~Context(){
    for(int i=0; i<this->nbParticles; i++){
        delete(this->particles[i]);
    }
}


void Context::createParticle(Vec2 pos){
    if(nbParticles < 100){
        this->particles[nbParticles] = new Particle(pos, Vec2{0,0});
        this->nbParticles++;
    }
}



// void Context::paintEvent(QPaintEvent *e){
//     QPainter p(this);
//     p.fillRect(rect(),QBrush(Qt::white));


//     for(int i=0; i<this->nbParticles; i++){
//         QRectF target(
//             this->particles[i]->pos.x - this->particles[i]->radius, this->particles[i]->pos.y - this->particles[i]->radius,
//             2.0F*this->particles[i]->radius, 2.0F*this->particles[i]->radius);
//         p.setPen(Qt::red);
//         p.setBrush(QBrush(Qt::red));
//         p.drawEllipse(target);
//     }
// }


// void Context::mouseDoubleClickEvent(QMouseEvent* event)
// {

//     this->createParticle(Vec2{event->position().x(),event->position().y()});
//     update();
// }


void Context::applyGravity(float dt){
    Vec2 g = {0.0,10.0};
    for(int i=0; i<this->nbParticles; i++){
        this->particles[i]->velocity.y += dt * g.y;
        this->particles[i]->pos.y += dt * this->particles[i]->velocity.y;
    }
}



void Context::updatePhysicalSystem(){
    this->applyGravity(0.016f);
    this->checkContacts();

}



double distance(Vec2 p1, Vec2 p2){
    return std::pow((p1.x-p2.x)*(p1.x-p2.x) + (p1.y-p2.y)*(p1.y-p2.y),1/2);
}

Vec2 diff(Vec2 p1, Vec2 p2){
    Vec2 p3;
    p3.x = p1.x - p2.x;
    p3.y = p1.y - p2.y;
    return p3;
}

Vec2 prodScalaire(double l, Vec2 p){
    Vec2 p3 = {};
    p3.x = p.x*l;
    p3.y = p.y*l;
    return p3;
}


void Context::checkContacts(){
    for(int i=0; i<this->nbParticles; i++){
        for(int j=0; j<i ; j++){
            if(distance(this->particles[i]->pos, this->particles[j]->pos) <= this->particles[i]->radius + this->particles[j]->radius){
                Vec2 P1 = this->particles[i]->pos;
                Vec2 P2 = this->particles[j]->pos;
                Vec2 n = diff(P1, P2);
                n = prodScalaire(n.norm(), n);

            }
        }
        }
}



