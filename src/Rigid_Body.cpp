#include "Rigid_Body.h"
#include "Vec2.h"

Rigid_Body::Rigid_Body(): location(Vec2()), velocity(Vec2()), netforce(Vec2()),accleration(Vec2()),mass (0),
angularDisplacement(0), angularVelocity(0), nettorque(0), inertia(0), dt(0.0166), angularAccleration(0), isStatic(false){}

Rigid_Body::Rigid_Body(Vec2& initLoc, double initMass) : Rigid_Body(){
    location = initLoc;
    if(initMass == 0){
        mass = 0;
        invmass = 0;
        beStatic();
    }
    else{   
        mass = initMass;
        invmass = 1 / mass;
    }

}



void Rigid_Body::changeloc(){
    location = location.add(velocity.Smult(dt));
}  //updating location every frame
void Rigid_Body::changevel(){
    velocity = velocity.add(accleration.Smult(dt));
}  //updating velocity every frame
void Rigid_Body::solveacc(){
    accleration = netforce.Smult(invmass);
}  //solve acceleration every frame
void Rigid_Body::addnforce(Vec2 f){
    netforce = netforce.add(f);
}  //calculating net force

void Rigid_Body::ForceatPoint(Vec2 f, Vec2 point){
    addnforce(f);
    Vec2 leverarm = point.subtract(location);

    double torque = leverarm.cross(f);
    nettorque += torque;
} //calculating forces that uscaes rotation
void Rigid_Body::changeangdis() {
    angularDisplacement += dt * angularVelocity; 
}  //updating angular location every frame
void Rigid_Body::changeangvel() {
    angularVelocity += dt * angularAccleration;
}  //updating angular velocity every frame
void Rigid_Body::changeangacc() {
    if (invinertia == 0){
        return;
    }
    angularAccleration += nettorque * invinertia;
}  //updating angular acceleration every frame

void Rigid_Body::beStatic(){
    isStatic = true;
}


