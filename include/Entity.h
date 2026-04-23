//a sturct that holds both shape and rigid body of a object
#ifndef ENTITY_H
#define ENTITY_H

#include "MyShape.h"
#include "Rigid_Body.h"

struct Entity{
    MyShape s;
    Rigid_Body RB;
    Entity(): s(), RB(){}
};

#endif