#include "rectanglecollider.h"



Vec2 getNormal(Vec2 p1, Vec2 p2){
    Vec2 tmp;
    tmp.x = (p2.y-p1.y);
    tmp.y = -(p2.x-p1.x);
    return tmp*(1/tmp.norm());
}


RectangleCollider::RectangleCollider(Vec2 lUpCorner,
                                     Vec2 rUpCorner,
                                     Vec2 lDownCorner,
                                     Vec2 rDownCorner)
{

    corners[0] = lUpCorner;
    corners[1] = rUpCorner;
    corners[2] = rDownCorner;
    corners[3] = lDownCorner;


    normals[0] = getNormal(corners[0], corners[1]);
    normals[1] = getNormal(corners[1], corners[2]);
    normals[2] = getNormal(corners[2], corners[3]);
    normals[3] = getNormal(corners[3], corners[0]);

    for (int i = 0; i < 4; i++) {
        colliders[i] = PlanCollider(corners[i], normals[i]);
    }


}


void RectangleCollider::checkContact(Particle& particle){
    bool check = true;
    double e = 0.8;
    double distances[4];
    int plusProche = 0;
    for (int i = 0; i < 4; i++) {
        distances[i] = (particle.pos - this->corners[i])*this->normals[i];
        if(distances[i] > distances[plusProche]){
            plusProche = i;
        }
    }
    double d = distances[plusProche];
    if(d > particle.radius){
        return;
    }

    Vec2 n = this->normals[plusProche];

    // printf("contact detected\n");


    particle.pos = particle.pos + n*(particle.radius - d);

    double Vn = particle.velocity*n;
        //printf("goes to %f, %f\n", particle.pos.x, particle.pos.y);
    if(Vn < 0){
        particle.velocity = particle.velocity - n*(1+e)*(particle.velocity * n);
    }







}



