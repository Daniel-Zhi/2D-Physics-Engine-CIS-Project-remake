//reason for creating a structure for collision: the object might bump into multiple object at a time
//and if created when collision happen, it will only take up storage spaces when it is not colliding.
#ifndef COLLISIONMANIFOLD_H
#define COLLISIONMANIFOLD_H

#include "Rigid_Body.h"
#include "MyShape.h"

using namespace sf;

struct CollisionManifold {
    Entity* A;
    Entity* B;
    std::vector<Vec2> Aaxis;
    std::vector<Vec2> Baxis;
    double penetration; // the overlap of two objects
    Vec2 normal;        // the normal direction appiled on object
    Vec2 contact;  // the contact point for the normal force
    char axis;
};

#endif
