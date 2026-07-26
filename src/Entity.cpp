#include "Entity.h"

Entity::Entity(Vec2 loc, double e, double mass, double length, double width){
    this->e = e;
    RB = new Rigid_Body(loc, mass);
    S = new Rectangle(length, width);
    if(mass == 0){
        RB->inertia = 0;
        RB->invinertia = 0;
    }
    else{
        RB->inertia = S->calInertia(mass);
        RB->invinertia = 1 / RB->inertia;
    }
    S->updatePosition(RB->location);
    myVertex.push_back(Vec2(RB->location.x - length / 2, RB->location.y - width / 2));
    myVertex.push_back(Vec2(RB->location.x + length / 2, RB->location.y - width / 2));
    myVertex.push_back(Vec2(RB->location.x + length / 2, RB->location.y + width / 2));
    myVertex.push_back(Vec2(RB->location.x - length / 2, RB->location.y + width / 2));
}

void Entity::changee(double newe){
    e = newe;
}

Entity::~Entity(){
    delete RB;
    delete S;
}

void Entity::rotateVertex(){
    Mat2 rotation(RB->angularDisplacement);
    myVertex[0] = rotation.multiplyVec(myVertex[0].subtract(RB->location)).add(RB->location);
    myVertex[1] = rotation.multiplyVec(myVertex[1].subtract(RB->location)).add(RB->location);
    myVertex[2] = rotation.multiplyVec(myVertex[2].subtract(RB->location)).add(RB->location);
    myVertex[3] = rotation.multiplyVec(myVertex[3].subtract(RB->location)).add(RB->location);
}

void Entity::update(){  //the point is contact point
    //updating linear
    RB->solveacc();
    RB->changevel();
    RB->changeloc();
    S->updatePosition(RB->location);

    //updating angular
    RB->changeangacc(); //change angular aceleration
    RB->changeangvel(); //change angular velocity
    RB->changeangdis(); //get angular displacement
    S->updateRotation(RB->angularDisplacement);

    //updating vertex(in an rotational senerio, we first move linear,then consider rotation)
    //linear part
    myVertex[0] = myVertex[0].add(RB->velocity.Smult(RB->dt));
    myVertex[1] = myVertex[1].add(RB->velocity.Smult(RB->dt));
    myVertex[2] = myVertex[2].add(RB->velocity.Smult(RB->dt));
    myVertex[3] = myVertex[3].add(RB->velocity.Smult(RB->dt));
    //rotation part
    rotateVertex();
    //reset net force and net torque every time so the system will do nothing if no force applies
    RB->netforce = Vec2();
    RB->nettorque = 0;
}