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
    vector<Entity*> bodies;   //the fixed bodies(barriers)
    vector<Collision*> collisions;
    Vec2 gravity;

    public:
    World();
    ~World();
    void addBody(Entity*);

    void step(); //does the calculation in respect to time
    void draw(sf::RenderWindow&); //draw the result for each frame to the interface
};


#endif