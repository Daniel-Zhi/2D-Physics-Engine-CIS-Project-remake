//this file will be the file to store characteristics of an object (physic wise)
//this is the file where the calculation happens when not colliding
//for example, in charge of position, velocity, gravity, acceleation eta
#ifndef RIGID_BODY_H
#define RIGID_BODY_H

#include <SFML/Graphics.hpp>
#include "Mat2.h"

using namespace sf;

class Rigid_Body{
    private:
    double dt;  //delta time
    Vec2 location;
    Vec2 velocity;
    Vec2 netforce;
    double mass;

    double angularDisplacement;
    double angularVelocity;
    double nettorque;
    double inertia;



    public:
    Rigid_Body();
    Rigid_Body(Vec2 initLoc, double initMass);  //initialize initial location and initial mass

    Vec2 changeloc(Vec2 v);  //updating location every frame
    Vec2 changevel(Vec2 a);  //updating velocity every frame
    Vec2 solveacc(Vec2 f);  //updating acceleration every frame
    Vec2 addnforce(Vec2 f);  //calculating net force

    Vec2 ForceatPoint(Vec2 f, Vec2 point); //calculating forces that causes rotation
    Vec2 changeangloc(Vec2 v);  //updating angular location every frame
    Vec2 changeangvel(Vec2 a);  //updating angular velocity every frame
    Vec2 changeangacc(Vec2 f);  //updating angular acceleration every frame



};


#endif