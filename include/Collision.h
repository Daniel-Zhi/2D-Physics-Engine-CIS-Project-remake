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
    double e;

    Collision(Entity*, Entity*);
    ~Collision();
    Vec2 calculateContact(int, char);

    bool checkCollision();
    void calculateImpulse();

    void positionCorrection();

    void update();
};

#endif