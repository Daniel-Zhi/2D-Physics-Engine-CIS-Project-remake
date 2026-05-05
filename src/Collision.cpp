#include "Collision.h"

Collision::Collision(){
    CM = new CollisionManifold;
}
//function for caulating axis for the Seperart Axis Theorem for collisions
void Collision::calculateNormal(){
    Mat2 rotation(0, -1, 1, 0);
    Vec2 basis;
    // improvement suggestion: use the % trick so you can link the last term to the first term (4 % 4 = 0)
    for(int i = 0; i < CM->A->myVertex.size() - 1 ; i++){
        //find rotation basis
        basis = rotation.multiplyVec(CM->A->myVertex[i+1].subtract(CM->A->myVertex[i]));
        //solve unit vectors
        double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
        basis = basis.Smult(1 / ratio);
        //add unit vectors add axis to normal
        CM->axis.push_back(basis); 
    }
    //find the 0 and 4 axis
    basis = rotation.multiplyVec(CM->A->myVertex[static_cast<int>(myVertex.size()-1)].subtract(CM->A->myVertex[0]));
    //solve unit vectors
    double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
    basis = basis.Smult(1 / ratio);
    //add unit vectors add axis to normal
    CM->axis.push_back(basis);  
}

Vec2 Collision::calculateContact(){
    
}

bool Collision::checkCollision(){
    double minA;
    double maxA;
    double minB;
    double maxB;
    for(int i = 0; i < CM->axis.size(); i++){
        //finding max and min values of A
        for(int j = 0; j < CM->A->myVertex.size(); j++){
            double A = CM->A->myVertex[j].dot(CM->axis[i]);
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
            double B = CM->B->myVertex[k].dot(CM->axis[i]);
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
    }
    return true;
}

Vec2 Collision::calculateImpulse(CollisionManifold* m){
    return {};
}