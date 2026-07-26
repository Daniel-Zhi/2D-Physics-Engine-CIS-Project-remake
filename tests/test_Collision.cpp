#include <cassert>
#include <iostream>
#include "Collision.h"

using namespace std;

bool test_calnormal();
bool test_calcontactpoint();
bool test_checkcollision();
bool test_calImpulse();
bool test_positionCorrection();

int main(){
    test_calcontactpoint();
    test_checkcollision();
    test_calImpulse();
    test_positionCorrection();
    return 0;
}

bool test_calcontactpoint(){
    Vec2 loc1(200, 200);
    Entity* E1 = new Entity(loc1,0.5, 10, 20 ,20);
    Vec2 loc2(224, 218);
    Entity* E2= new Entity(loc2,0.5, 10, 30, 20);
    Collision C(E1, E2);
    assert(C.calculateContact(1, 'A').x == 209);
    assert(C.calculateContact(1, 'A').y == 208);
    assert(C.calculateContact(2, 'A').x == 209);
    assert(C.calculateContact(2, 'A').y == 208);
    assert(C.calculateContact(3, 'A').x == 239);
    assert(C.calculateContact(3, 'A').y == 208);
    assert(C.calculateContact(0, 'A').x == 209);
    assert(C.calculateContact(0, 'A').y == 228);
    assert(C.calculateContact(1, 'B').x == 190);
    assert(C.calculateContact(1, 'B').y == 210);
    assert(C.calculateContact(2, 'B').x == 210);
    assert(C.calculateContact(2, 'B').y == 190);
    assert(C.calculateContact(3, 'B').x == 210);
    assert(C.calculateContact(3, 'B').y == 210);
    assert(C.calculateContact(0, 'B').x == 210);
    assert(C.calculateContact(0, 'B').y == 210);
    return true;
}

bool test_checkcollision(){
    Vec2 loc1(200, 200);
    Entity* E1 = new Entity(loc1, 0.5, 10, 20 ,20);
    Vec2 loc2(224, 218);
    Entity* E2= new Entity(loc2, 0.5, 10, 30, 20);
    Collision C1(E1, E2);
    if(C1.checkCollision()){
        // std::cout << "contact point x coordinate:" << C1.CM->contact.x << std::endl;
        // std::cout << "contact point y coordinate:" << C1.CM->contact.y << std::endl;
        // std::cout << "normal x coordinate:" << C1.CM->normal.x << std::endl;
        // std::cout << "normal y coordinate:" << C1.CM->normal.y << std::endl;
    }
    return true;
}

bool test_calImpulse(){
    Vec2 loc1(200, 200);
    Entity* E1 = new Entity(loc1, 0.5, 10, 20 ,20);
    Vec2 loc2(224, 218);
    Entity* E2= new Entity(loc2, 0.5, 10, 30, 20);

    E1->RB->velocity = Vec2(10.0, 10.0);
    E2->RB->velocity = Vec2(-10.0, -10.0);

    Collision C(E1, E2);
    C.checkCollision();
    C.calculateImpulse();
    // std::cout << "A velocity.x is: " << C.CM->A->RB->velocity.x << std::endl;
    // std::cout << "A velocity.y is: " << C.CM->A->RB->velocity.y << std::endl;
    // std::cout << "B velocity.x is: " << C.CM->B->RB->velocity.x << std::endl;
    // std::cout << "B velocity.y is: " << C.CM->B->RB->velocity.y << std::endl;
    // std::cout << "A angular velocity is: " << C.CM->A->RB->angularVelocity << std::endl;
    // std::cout << "B angular velocity is: " << C.CM->B->RB->angularVelocity << std::endl;
    return true;
}

bool test_positionCorrection(){
    Vec2 loc1(200, 200);
    Entity* E1 = new Entity(loc1, 0.5, 10, 20 ,20);
    Vec2 loc2(224, 218);
    Entity* E2= new Entity(loc2, 0.5, 10, 30, 20);

    E1->RB->velocity = Vec2(10.0, 10.0);
    E2->RB->velocity = Vec2(-10.0, -10.0);

    Collision C(E1, E2);
    C.checkCollision();
    C.calculateImpulse();
    C.positionCorrection();
    // std::cout << "A velocity.x is: " << C.CM->A->RB->location.x << std::endl;
    // std::cout << "A velocity.y is: " << C.CM->A->RB->location.y << std::endl;
    // std::cout << "B velocity.x is: " << C.CM->B->RB->location.x << std::endl;
    // std::cout << "B velocity.y is: " << C.CM->B->RB->location.y << std::endl;
    return true;
}