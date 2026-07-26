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
    double invmass;
    double resolution;

    double angularDisplacement;
    double angularVelocity;
    double angularAccleration;
    double nettorque;
    double inertia;
    double invinertia;

    bool isStatic;

    Rigid_Body();
    Rigid_Body(Vec2&, double);  //initialize initial location and initial mass

    void changeloc();  //updating location every frame
    void changevel();  //updating velocity every frame
    void solveacc();  //updating acceleration every frame
    void addnforce(Vec2 f);  //calculating net force

    void ForceatPoint(Vec2 f, Vec2 point); //calculating forces that causes rotation
    void changeangdis();  //updating angular location every frame
    void changeangvel();  //updating angular velocity every frame
    void changeangacc();  //updating angular acceleration every frame

    void beStatic();

    void applyImpluse();
    void applyOppImpluse();




};


#endif