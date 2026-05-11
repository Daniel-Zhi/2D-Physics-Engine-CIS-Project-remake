#include <cassert>
#include "Mat2.h"

bool test_constructor();
bool test_transpose();
bool test_multiplyVec();

int main(){
    test_constructor();
    test_transpose();
    test_multiplyVec();
    return 0;
}

bool test_constructor(){
    Mat2 m1;
    Mat2 m2(0,-1,1,0);
    Mat2 m3(myMath::Pi / 2);
    assert(m1.a == 0);
    assert(m1.b == 0);
    assert(m1.c == 0);
    assert(m1.d == 0);
    assert(m2.a == 0);
    assert(m2.b == -1);
    assert(m2.c == 1);
    assert(m2.d == 0);
    assert(m3.a == cos(myMath::Pi / 2));
    assert(m3.b == -sin(myMath::Pi / 2));
    assert(m3.c == sin(myMath::Pi / 2));
    assert(m3.d == cos(myMath::Pi / 2));
    return true;
}

bool test_transpose(){
    Mat2 m1;
    Mat2 m2(0,-1,1,0);
    Mat2 m3(myMath::Pi / 2);

    m1.transpose();
    m2.transpose();
    m3.transpose();

    assert(m1.a == 0);
    assert(m1.b == 0);
    assert(m1.c == 0);
    assert(m1.d == 0);
    assert(m2.a == 0);
    assert(m2.b == 1);
    assert(m2.c == -1);
    assert(m2.d == 0);
    assert(m3.a == cos(myMath::Pi / 2));
    assert(m3.b == sin(myMath::Pi / 2));
    assert(m3.c == -sin(myMath::Pi / 2));
    assert(m3.d == cos(myMath::Pi / 2));
    return true;
} 
bool test_multiplyVec(){
    Mat2 m1(0,-1,1,0);
    Vec2 v1(1,0);
    assert(m1.multiplyVec(v1).x == 0);
    assert(m1.multiplyVec(v1).y == 1);
    return true;
}