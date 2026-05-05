#include "Mat2.h"

Mat2::Mat2(){
    a = 0;
    b = 0;
    c = 0;
    d = 0;
}

Mat2::Mat2(double a,double b,double c, double d){
    this -> a = a;
    this -> b = b;
    this -> c = c;
    this -> d = d;
}

Mat2::Mat2(double angle){
    a = cos(angle);
    b = -sin(angle);
    c = sin(angle);
    d = cos(angle);
} //create rotation matrix with angle

void Mat2::transpose(){
    double temp = b;
    b = c;
    c = temp;
} 

Vec2 Mat2::multiplyVec(Vec2 v){
    Vec2 result;
    result.x = v.x * a + v.y * b;
    result.x = v.x * c + v.y * d;
    return result;
} 