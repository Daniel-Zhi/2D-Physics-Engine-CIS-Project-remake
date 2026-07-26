#include "World.h"    

World::World(): gravity(Vec2(0, 980)){}

World::~World(){
    for (Entity* body : bodies){
        delete body;
    }
    bodies.clear();

    for (Collision* collision : collisions){
        delete collision;
    }
    collisions.clear();
}

void World::addBody(Entity* body){
    bodies.push_back(body);
    for(int i = 1; i < bodies.size(); i++){
        Collision* C = new Collision(bodies[i - 1], bodies[bodies.size() - 1]);
        collisions.push_back(C);
    }
}

void World::step(){
    //add gravity and move
    for(int i = 0; i < bodies.size(); i++){
        bodies[i]->RB->addnforce(gravity);
        bodies[i]->update();
    }

    //collisions
    for(int i = 0; i < collisions.size(); i++){
        if(collisions[i]->checkCollision()){
            collisions[i]->calculateImpulse();
            collisions[i]->positionCorrection();
        }
    }
    return;
} //does the calculation in respect to time
void World::draw(sf::RenderWindow& RW){
    for(Entity* body : bodies){
        RW.draw(body->S->getShape());
    }
} //draw the result for each frame to the interface