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
        CM->Aaxis.push_back(basis); 
    }
    //find the 0 and 4 axis
    basis = rotation.multiplyVec(CM->A->myVertex[static_cast<int>(myVertex.size()-1)].subtract(CM->A->myVertex[0]));
    //solve unit vectors
    double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
    basis = basis.Smult(1 / ratio);
    //add unit vectors add axis to normal
    CM->Aaxis.push_back(basis); 
    //again for B 
    for(int i = 0; i < CM->B->myVertex.size() - 1 ; i++){
        //find rotation basis
        basis = rotation.multiplyVec(CM->A->myVertex[i+1].subtract(CM->A->myVertex[i]));
        //solve unit vectors
        double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
        basis = basis.Smult(1 / ratio);
        //add unit vectors add axis to normal
        CM->Baxis.push_back(basis); 
    }
    //find the 0 and 4 axis
    basis = rotation.multiplyVec(CM->A->myVertex[static_cast<int>(myVertex.size()-1)].subtract(CM->A->myVertex[0]));
    //solve unit vectors
    double ratio = pow(pow(basis.x, 2) + pow(basis.y, 2), 0.5);
    basis = basis.Smult(1 / ratio);
    //add unit vectors add axis to normal
    CM->Baxis.push_back(basis);  
}
//to calculate the contact point, you need to find two things
//first the smallest overlap of the projection of vertex(becuase dt is really really small, if you penetrate something, it will only penetrate through a little bit)
//second the furthest penetration vertex of the smallest overlap(becuase that is the point that does the most efect and urgently need to be pushed out)
Vec2 Collision::calculateContact(double index, char axis){
    double minA;
    double maxA;
    double minB;
    double maxB;
    //first we need minAB and maxAB to determine which side did the object collide from
    if(axis == 'A'){
        for(int i = 0; i < CM->A->myVertex.size(); i++){
            double A = CM->A->myVertex[i].dot(CM->Aaxis[index]);
            if(i == 0){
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
        for(int j = 0; j < CM->B->myVertex.size(); j++){  
            double B = CM->B->myVertex[j].dot(CM->Aaxis[index]);
            if(j == 0){
                maxB = B;
                minB = maxB;
            }
            if(B > maxB){
                maxB = B;
            }
            if(B < minB){
                minB = B;
            }
        if(maxB < maxA && maxB > minA){
            double furthest = CM->B->myVertex[0].dot(CM->Aaxis[index]) - minA;
            double furthestindex = 0;
            for(int i = 1; i < CM->B->myVertex.size(); i++){
                if(CM->B->myVertex[i].dot(CM->Aaxis[index]) - minA > furthest){
                    furthest = CM->B->myVertex[i].dot(CM->Aaxis[index]) - minA;
                    furthestindex = i;
                }
            }
            return CM->B->myVertex[furthestindex];
        }
        else{
            double furthest = maxA - CM->B->myVertex[0].dot(CM->Aaxis[index]);
            double furthestindex = 0;
            for(int j = 1; j < CM->B->myVertex.size(); j++){
                if(maxA - CM->B->myVertex[0].dot(CM->Aaxis[index]) > furthest){
                    furthest = maxA - CM->B->myVertex[0].dot(CM->Aaxis[index]);
                    furthestindex = j;
                }
            }
            return CM->B->myVertex[furthestindex];
        }
        }
    }
    else{
        for(int i = 0; i < CM->A->myVertex.size(); i++){
            double A = CM->A->myVertex[i].dot(CM->Baxis[index]);
            if(i == 0){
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
        for(int j = 0; j < CM->B->myVertex.size(); j++){  
            double B = CM->B->myVertex[j].dot(CM->Baxis[index]);
            if(j == 0){
                maxB = B;
                minB = maxB;
            }
            if(B > maxB){
                maxB = B;
            }
            if(B < minB){
                minB = B;
            }
        if(maxB < maxA && maxB > minA){
            double furthest = CM->A->myVertex[0].dot(CM->Baxis[index]) - minB;
            double furthestindex = 0;
            for(int i = 1; i < CM->A->myVertex.size(); i++){
                if(CM->A->myVertex[i].dot(CM->Baxis[index]) - minB > furthest){
                    furthest = CM->A->myVertex[i].dot(CM->Baxis[index]) - minB;
                    furthestindex = i;
                }
            }
            return CM->A->myVertex[furthestindex];
        }
        else{
            double furthest = maxA - CM->A->myVertex[0].dot(CM->Aaxis[index]);
            double furthestindex = 0;
            for(int j = 1; j < CM->A->myVertex.size(); j++){
                if(maxA - CM->A->myVertex[0].dot(CM->Aaxis[index]) > furthest){
                    furthest = maxA - CM->A->myVertex[0].dot(CM->Aaxis[index]);
                    furthestindex = j;
                }
            }
            return CM->A->myVertex[furthestindex];
        }
        }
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
        else if(minA < maxB && minA > minB){
            Aoverlap.push_back(maxB - minA);
        }
        else{
            Aoverlap.push_back(maxA - minB);
        }

        //call calculate contact point function
        double smallestoverlap = Aoverlap[0];
        double smallestindex = 0;
        for (int i = 1; i < Aoverlap.size(); i++){
            if(Aoverlap[i] < smallestoverlap)
                smallestoverlap = Aoverlap[i];
                double smallestindex = 0;
        }
        calculateContact(smallestindex, 'A'); //Aaxis[i]
    }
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
    else if(minA < maxB && minA > minB){
        Boverlap.push_back(maxB - minA);
    }
    else{
        Boverlap.push_back(maxA - minB);
    }

    //call calculate contact point function
    double smallestoverlap = Boverlap[0];
    double smallestindex = 0;
    for (int i = 1; i < Boverlap.size(); i++){
        if(Boverlap[i] < smallestoverlap)
        smallestoverlap = Boverlap[i];
        smallestindex = i;
    }
    calculateContact(smallestindex, 'B'); //Baxis[i]
}
    return true;
}

Vec2 Collision::calculateImpulse(CollisionManifold* m){
    return {};
}