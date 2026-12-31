#ifndef PLANCOLLIDER_H
#define PLANCOLLIDER_H
#include "mycollider.h"


class PlanCollider : public MyCollider
{
public:
    PlanCollider();
    PlanCollider(Vec2 p, Vec2 n);
    void checkContact(Particle& particle);


    Vec2 p;
    Vec2 n;


private:


};

#endif // PLANCOLLIDER_H
