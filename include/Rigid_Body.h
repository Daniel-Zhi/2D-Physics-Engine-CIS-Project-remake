//this file will be the file to store characteristics of an object (physic wise)
//this is the file where the calculation happens when not colliding
//for example, in charge of position, velocity, gravity, acceleation eta
#ifndef RIGID_BODY_H
#define RIGID_BODY_H

#include <SFML/Graphics.hpp>
#include "Mat2.h"

using namespace sf;

class Rigid_Body{
    public:
    double dt;  //delta time
    Vec2 location;
    Vec2 velocity;
    Vec2 accleration;
    Vec2 netforce;
    double mass;

    double angularDisplacement;
    double angularVelocity;
    double angularAccleration;
    double nettorque;
    double inertia;

    Rigid_Body();
    Rigid_Body(Vec2 initLoc, double initMass);  //initialize initial location and initial mass

    void changeloc(Vec2 v);  //updating location every frame
    void changevel(Vec2 a);  //updating velocity every frame
    void solveacc(Vec2 f);  //updating acceleration every frame
    void addnforce(Vec2 f);  //calculating net force

    void ForceatPoint(Vec2 f, Vec2 point); //calculating forces that causes rotation
    void changeangloc();  //updating angular location every frame
    void changeangvel();  //updating angular velocity every frame
    void changeangacc();  //updating angular acceleration every frame

    void applyImpluse();
    void applyOppImpluse();




};


#endif