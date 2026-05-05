#include "Entity.h"

Entity::Entity(Vec2 loc, double mass, double length, double width){
    RB = new Rigid_Body(loc, mass);
    s = new Rectangle(length, width);
    myVertex->push_back(Vec2(RB.location.x - length / 2, RB.location.y + width / 2));
    myVertex->push_back(Vec2(RB.location.x + length / 2, RB.location.y + width / 2));
    myVertex->push_back(Vec2(RB.location.x - length / 2, RB.location.y - width / 2));
    myVertex->push_back(Vec2(RB.location.x + length / 2, RB.location.y + width / 2));
}

Entity::~Entity(){
    delete RB;
    delete S;
}

void Entity::changeVertex(){
    Mat2 rotation(angularDisplacement);
    myVertex[0] = rotation(myVertex[0]);
    myVertex[1] = rotation(myVertex[1]);
    myVertex[2] = rotation(myVertex[2]);
    myVertex[3] = rotation(myVertex[3]);
}

void Entity::update(Vec2 force, Vec2 point){  //the point is contact point
    //updating linear
    RB->addnforce(force);
    RB->solveacc();
    RB->changeangvel();
    RB->changeangloc();

    //updating angular
    RB->ForceatPoint(force, point); //find torque
    RB->changeangacc(); //change angular aceleration
    RB->changeangvel(); //change angular velocity
    RB->changeangdis(); //get angular displacement

    //updating vertex(in an rotational senerio, we first move linear,then consider rotation)
    //linear part
    myVertex[0] = myVertex[0].add(RB->velocity.Smult(dt));
    myVertex[1] = myVertex[1].add(RB->velocity.Smult(dt));
    myVertex[2] = myVertex[2].add(RB->velocity.Smult(dt));
    myVertex[3] = myVertex[3].add(RB->velocity.Smult(dt));
    //rotation part
    changeVertex(RB->angularDisplacement);
    //reset net force and net torque every time so the system will do nothing if no force applies
    RB->netforce = Vec2();
    RB->nettorque = Vec2();
}