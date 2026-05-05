// the class to manage timelines and obejects 
//without this class, the rigid body class and the collision class don't know when to operate
//draw the image of collision, taking putting multiple objects in a single world, eta
#ifndef WORLD_H
#define WORLD_H

#include <SFML/Graphics.hpp>
#include "Collision.h"
#include <vector>

using namespace sf;
using namespace std;

class World{
    private:
    vector<Rigid_Body*> bodies;   //the fixed bodies(barriers)
    Vec2 gravity;

    public:
    World();
    void addBody(Rigid_Body* b, MyShape s);

    void step(); //does the calculation in respect to time
    void draw(); //draw the result for each frame to the interface
};


#endif