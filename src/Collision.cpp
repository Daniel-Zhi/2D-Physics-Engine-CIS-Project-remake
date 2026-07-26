#include "Collision.h"
#include <iostream>

using namespace std;

Collision::Collision(Entity* E1, Entity* E2){
    CM = new CollisionManifold;
    CM->A = E1;
    CM->B = E2;
    e = std::min(E1->e, E2->e);
}

Collision::~Collision(){
    delete CM;
}

//function for caulating axis for the Seperart Axis Theorem for collisions
//to calculate the contact point, you need to find two things
//first the smallest overlap of the projection of vertex(becuase dt is really really small, if you penetrate something, it will only penetrate through a little bit)
//second the furthest penetration vertex of the smallest overlap(becuase that is the point that does the most efect and urgently need to be pushed out)
Vec2 Collision::calculateContact(int index, char axis){
    //first we need minAB and maxAB to determine which side did the object collide from
    if(axis == 'A'){
        double minBprojection = CM->B->myVertex[0].dot(CM->Aaxis[index]);
        vector <int> minBindex;
        minBindex.push_back(0);
        int counter = 1;
        for(int i = 1; i < CM->B->myVertex.size(); i++){  
            double B = CM->B->myVertex[i].dot(CM->Aaxis[index]);
            if(B < minBprojection){
                minBprojection = B;
                minBindex.clear();
                counter = 0;
                minBindex.push_back(i);
                counter += 1;
            }
            else if(std::abs(B - minBprojection) < 0.0001){
                minBindex.push_back(i);
                counter += 1;
            }
            else{
                continue;
            }
        }
        double minBdistance = CM->B->myVertex[minBindex[0]].subtract(CM->A->RB->location).magnitude();
        int actualminBindex = 0;
        for(int j = 1; j < counter; j++){
            if(CM->B->myVertex[minBindex[j]].subtract(CM->A->RB->location).magnitude() < minBdistance){
                minBdistance = CM->B->myVertex[minBindex[j]].subtract(CM->A->RB->location).magnitude();
                actualminBindex = j;
            }
        }
        return CM->B->myVertex[minBindex[actualminBindex]];
    }
    else if(axis == 'B'){
        double minAprojection = CM->A->myVertex[0].dot(CM->Baxis[index]);
        vector <int> minAindex;
        minAindex.push_back(0);
        int counter = 1;
        for(int i = 1; i < CM->A->myVertex.size(); i++){  
            double A = CM->A->myVertex[i].dot(CM->Baxis[index]);
            if(A < minAprojection){
                minAprojection = A;
                minAindex.clear();
                counter = 0;
                minAindex.push_back(i);
                counter += 1;
            }
            else if(std::abs(A - minAprojection) < 0.0001){
                minAindex.push_back(i);
                counter += 1;
            }
            else{
                continue;
            }
        }
        double minAdistance = CM->A->myVertex[minAindex[0]].subtract(CM->B->RB->location).magnitude();
        int actualminAindex = 0;
        for(int j = 1; j < counter; j++){
            if(CM->A->myVertex[minAindex[j]].subtract(CM->B->RB->location).magnitude() < minAdistance){
                minAdistance = CM->A->myVertex[minAindex[j]].subtract(CM->B->RB->location).magnitude();
                actualminAindex = j;
            }
        }
        return CM->A->myVertex[minAindex[actualminAindex]];
    }
    else{
        return Vec2();
    }

}


//two jobs for checkcollision
//first check whether the objects are colliding
//second store the information of overlap so that it will be easier to reuse the function
bool Collision::checkCollision(){
    double minA;
    double maxA;
    double minB;
    double maxB;
    std::vector<double> Aoverlap;
    std::vector<double> Boverlap;
    int smallestindexA = 0;
    int smallestindexB = 0;
    Mat2 rotation(0, 1, -1, 0);
    Vec2 basis;

    CM->Aaxis.clear();
    CM->Baxis.clear();
    //CALCULATING NORMAL!!!
    // improvement suggestion: use the % trick so you can link the last term to the first term (4 % 4 = 0)
    for(int i = 0; i < CM->A->myVertex.size(); i++){
        //find rotation basis
        basis = rotation.multiplyVec(CM->A->myVertex[(i+1) % CM->A->myVertex.size()].subtract(CM->A->myVertex[i]));
        //solve unit vectors
        double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
        basis = basis.Smult(1 / ratio);
        //add unit vectors add axis to normal
        CM->Aaxis.push_back(basis); 
    }
    //again for B 
    for(int i = 0; i < CM->B->myVertex.size(); i++){
        //find rotation basis
        basis = rotation.multiplyVec(CM->B->myVertex[(i+1) % CM->B->myVertex.size()].subtract(CM->B->myVertex[i]));
        //solve unit vectors
        double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
        basis = basis.Smult(1 / ratio);
        //add unit vectors add axis to normal
        CM->Baxis.push_back(basis); 
    }

    //find overlap with A axis
    for(int i = 0; i < CM->Aaxis.size(); i++){
        //finding max and min values of A
        for(int j = 0; j < CM->A->myVertex.size(); j++){
            double A = CM->A->myVertex[j].dot(CM->Aaxis[i]);
            if(j == 0){
                maxA = A;
                minA = maxA;
            }
            if(A > maxA){
                maxA = A;
            }
            if(A < minA){
                minA = A;
            }
        }
        //finding max and min values of B
        for(int k = 0; k < CM->B->myVertex.size(); k++){  
            double B = CM->B->myVertex[k].dot(CM->Aaxis[i]);
            if(k == 0){
                maxB = B;
                minB = maxB;
            }
            if(B > maxB){
                maxB = B;
            }
            if(B < minB){
                minB = B;
            }
        }
        if(minA > maxB || maxA < minB){  //if there happens to be at least one gap in the axis test, the object is not colliding
            return false;
        }
        //this is for finding the smallest overlap
        else{
            Aoverlap.push_back(std::min(maxA, maxB) - std::max(minA, minB));
        }
    }
    //call calculate contact point function
    double smallestoverlapA = Aoverlap[0];

    for (int l = 1; l < Aoverlap.size(); l++){
        if(Aoverlap[l] < smallestoverlapA){
            smallestoverlapA = Aoverlap[l];
            smallestindexA = l;
        }
        else if(Aoverlap[l] == smallestoverlapA){
            if(CM->Aaxis[l].dot(CM->B->RB->location.subtract(CM->A->RB->location)) > 0){
                smallestoverlapA = Aoverlap[l];
                smallestindexA = l;
            } ;
        }
    }


    //find overlap with B axis
    for(int i = 0; i < CM->Baxis.size(); i++){
        //finding max and min values of A
        for(int j = 0; j < CM->A->myVertex.size(); j++){
            double A = CM->A->myVertex[j].dot(CM->Baxis[i]);
            if(j == 0){
                maxA = A;
                minA = maxA;
            }
            if(A > maxA){
                maxA = A;
            }
            if(A < minA){
                minA = A;
            }
        }
        //finding max and min values of B
        for(int k = 0; k < CM->B->myVertex.size(); k++){  
            double B = CM->B->myVertex[k].dot(CM->Baxis[i]);
            if(k == 0){
                maxB = B;
                minB = maxB;
            }
            if(B > maxB){
                maxB = B;
            }
            if(B < minB){
                minB = B;
            }
        }
        if(minA > maxB || maxA < minB){  //if there happens to be at least one gap in the axis test, the object is not colliding
            return false;
        }
            //this is for finding the smallest overlap
        else{
            Boverlap.push_back(std::min(maxA, maxB) - std::max(minA, minB));
        }
    }
    //call calculate contact point function
    double smallestoverlapB = Boverlap[0];
    for (int l = 1; l < Boverlap.size(); l++){
        if(Boverlap[l] < smallestoverlapB){
            smallestoverlapB = Boverlap[l];
            smallestindexB = l;
        }
        else if(Boverlap[l] == smallestoverlapB){
            if(CM->Baxis[l].dot(CM->A->RB->location.subtract(CM->B->RB->location)) > 0){
                smallestoverlapB = Boverlap[l];
                smallestindexB = l;
            } ;
        }
    }

    if(Aoverlap[smallestindexA] < Boverlap[smallestindexB]){
        CM->normal = CM->Aaxis[smallestindexA];
        CM->penetration = Aoverlap[smallestindexA];
        CM->axis = 'A';
        CM->contact = calculateContact(smallestindexA , CM->axis);
    }
    else{
        CM->normal = CM->Baxis[smallestindexB];
        CM->penetration = Boverlap[smallestindexB];
        CM->axis = 'B';
        CM->contact = calculateContact(smallestindexB , CM->axis);
    }
    return true;
    
}

void Collision::calculateImpulse(){
    //Calculate Position Vectors to Contact Point
    Vec2 distanceA = CM->contact.subtract(CM->A->RB->location);
    Vec2 distanceB = CM->contact.subtract(CM->B->RB->location);

    //Calculate Velocity at Contact Point
    Vec2 velConA = CM->A->RB->velocity.add(distanceA.Scross(CM->A->RB->angularVelocity));
    Vec2 velConB = CM->B->RB->velocity.add(distanceB.Scross(CM->B->RB->angularVelocity));

    //Calculate relative Velocity
    Vec2 velrel;
    if(CM->axis == 'A'){
        velrel = velConB.subtract(velConA);
    }
    else{
        velrel = velConA.subtract(velConB);
    }

    double velnormal = velrel.dot(CM->normal);
    if(velnormal >= 0){
        return; //if the objects are seperating, don't calculate
    } 

    //Calculate Impulse Scalar(j)
    double j = (velrel.dot(CM->normal) * (-(1+ e))) / (CM->A->RB->invmass + CM->B->RB->invmass + (distanceA.cross(CM->normal) * distanceA.cross(CM->normal) * CM->A->RB->invinertia) + (distanceB.cross(CM->normal) * distanceB.cross(CM->normal) * CM->B->RB->invinertia));
    
    //apply Impulse Scalar(j)
    if(CM->axis == 'A'){
        CM->A->RB->velocity = CM->A->RB->velocity.subtract(CM->normal.Smult(j * CM->A->RB->invmass));
        CM->B->RB->velocity = CM->B->RB->velocity.add(CM->normal.Smult(j * CM->B->RB->invmass));
        CM->A->RB->angularVelocity -= distanceA.cross(CM->normal) * j * CM->A->RB->invinertia;
        CM->B->RB->angularVelocity += distanceB.cross(CM->normal) * j * CM->B->RB->invinertia;
    }
    else{
        CM->A->RB->velocity = CM->A->RB->velocity.add(CM->normal.Smult(j * CM->A->RB->invmass));
        CM->B->RB->velocity = CM->B->RB->velocity.subtract(CM->normal.Smult(j * CM->B->RB->invmass));
        CM->A->RB->angularVelocity += distanceA.cross(CM->normal) * j * CM->A->RB->invinertia;
        CM->B->RB->angularVelocity -= distanceB.cross(CM->normal) * j * CM->B->RB->invinertia;
    }
}

void Collision::positionCorrection() {
    double slop = 0.05; //A tiny penetration threshold where correction isn't applied.
    double percent = 0.8; //to smooth out the correction across frames rather than snapping 100% of the position in a single frame.

    Vec2 Correction = CM->normal.Smult(std::max(CM->penetration - slop, 0.0) / (CM->A->RB->invmass + CM->B->RB->invmass) * percent);

    if(CM->axis == 'A'){
        if(!(CM->A->RB->mass == 0)){
            CM->A->RB->location = CM->A->RB->location.subtract(Correction.Smult(CM->A->RB->invmass));
            for(int i=0; i<4; i++) {
                CM->A->myVertex[i] = CM->A->myVertex[i].subtract(Correction.Smult(CM->A->RB->invmass));
            }
        }
        if(!(CM->B->RB->mass == 0)){
            CM->B->RB->location = CM->B->RB->location.add(Correction.Smult(CM->B->RB->invmass));
            for(int i=0; i<4; i++) {
                CM->B->myVertex[i] = CM->B->myVertex[i].add(Correction.Smult(CM->B->RB->invmass));
            }
        }
    }
    else{
        if(!(CM->A->RB->mass == 0)){
            CM->A->RB->location = CM->A->RB->location.add(Correction.Smult(CM->A->RB->invmass));
            for(int i=0; i<4; i++) {
                CM->A->myVertex[i] = CM->A->myVertex[i].add(Correction.Smult(CM->A->RB->invmass));
            }
        }
        if(!(CM->B->RB->mass == 0)){
            CM->B->RB->location = CM->B->RB->location.subtract(Correction.Smult(CM->B->RB->invmass));
            for(int i=0; i<4; i++) {
                CM->A->myVertex[i] = CM->A->myVertex[i].subtract(Correction.Smult(CM->A->RB->invmass));
            }
        }
    }
}

void Collision::update(){
    CM->A->update();
    CM->B->update();
}