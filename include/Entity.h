//a sturct that holds both shape and rigid body of a object
#ifndef ENTITY_H
#define ENTITY_H

#include "MyShape.h"
#include "Rigid_Body.h"

class Entity{
    public:
    MyShape* S; //learnt from gemini: if you want to use derived classes, the best way is to use pointers so that it won't have problem even if you use its derived classes
    Rigid_Body* RB; //also, if you use pointers, you won't need to worry you must use the initial member list for initializing the class
    double e;

    std::vector<Vec2> myVertex;  //vector to store vertexs

    void changee(double);

    Entity(Vec2 loc, double e ,double mass, double length, double width); //constructor for rectangle
    ~Entity();

    void rotateVertex(); //vertex changes when rotating

    void update(); //the function that modifies every information in every frame

};

#endif