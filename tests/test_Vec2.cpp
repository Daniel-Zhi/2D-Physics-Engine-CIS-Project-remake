#include <cassert>
#include "Vec2.h"
#include <iostream>

bool test_magnitude();
bool test_dot();//dot product
bool test_cross(); //cross product
bool test_add();//vector addition
bool test_subtract(); //vector subtract
bool test_Smult(); //Scalar Multiplication
bool test_Sdiv();//Scalar Division


int main(){
    if(test_magnitude()){
        std::cout << "test_magnitude passed!" << std::endl;
    }
    if(test_dot()){
        std::cout << "test_dot passed!" << std::endl;
    }
    if(test_cross()){
        std::cout << "test_cross passed!" << std::endl;
    }
    if(test_add()){
        std::cout << "test_add passed!" << std::endl;
    }
    if(test_subtract()){
        std::cout << "test_subtract passed!" << std::endl;
    }
    if(test_Smult()){
        std::cout << "test_Smult passed!" << std::endl;
    }

}

bool test_magnitude(){
    Vec2 v1;
    Vec2 v2(3,4);
    assert(v1.magnitude() == 0);
    assert(v2.magnitude() == 5);
    return true;
}
bool test_dot(){
    Vec2 v1;
    Vec2 v2(3,4);
    Vec2 v3(5,6);
    assert(v2.dot(v1) == 0);
    assert(v2.dot(v3) == 39);
    return true;
} //dot product
bool test_cross(){
    Vec2 v1;
    Vec2 v2(3,4);
    Vec2 v3(5,6);
    assert(v2.cross(v1) == 0);
    assert(v2.cross(v3) == -2);
    return true;
} //cross product
bool test_add(){
    Vec2 v1;
    Vec2 v2(3,4);
    Vec2 v3(5,6);
    assert(v2.add(v1).x == 3);
    assert(v2.add(v1).y == 4);
    assert(v2.add(v3).x == 8);
    assert(v2.add(v3).y == 10);
    return true;
} //vector addition
bool test_subtract(){
    Vec2 v1;
    Vec2 v2(3,4);
    Vec2 v3(5,6);
    assert(v2.subtract(v1).x == 3);
    assert(v2.subtract(v1).y == 4);
    assert(v2.subtract(v3).x == -2);
    assert(v2.subtract(v3).y == -2);
    return true;
} //vector subtract
bool test_Smult(){
    Vec2 v1;
    Vec2 v2(3,4);
    Vec2 v3(5,6);
    assert(v1.Smult(3).x == 0);
    assert(v1.Smult(3).y == 0);
    assert(v2.Smult(5).x == 15);
    assert(v2.Smult(5).y == 20);
    assert(v3.Smult(-4).x == -20);
    assert(v3.Smult(-5).y == -30);
    return true;
} //Scalar Multiplication