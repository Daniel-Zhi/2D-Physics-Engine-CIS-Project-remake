//the file that does calculates the data changes at the exacte moment of collision
//including identifying whether two shapes are touching
#ifndef COLLISION_H
#define COLLISION_H

#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "CollisionManifold.h"

using namespace sf;

class Collision{
    public:
    CollisionManifold* CM;

    Collision(){}
    double calculatePenetration();
    void calculateNormal(CollisionManifold CM);
    Vec2 calculateContact(CollisionManifold CM);

    void checkCollision();
    Vec2 calculateImpulse(CollisionManifold* m);

};

#endif