#include "Vec2.h"
#include <cmath>

Vec2::Vec2(): x(0), y(0){}

Vec2::Vec2(double x,double y) : x(x) , y(y) {}

double Vec2::magnitude(){
    return pow(x*x+y*y, 0.5);
}

double Vec2::dot(Vec2 v){
    return x * v.x + y * v.y;
} //dot product

double Vec2::cross(Vec2 v){
    return x * v.y - v.x * y;
} //cross product

Vec2 Vec2::add(Vec2 v){
    Vec2 sum;
    sum.x = x + v.x;
    sum.y = y + v.y;
    return sum;
} //vector addition

Vec2 Vec2::subtract(const Vec2 v){
    Vec2 difference;
    difference.x = x - v.x;
    difference.y = y - v.y;
    return difference;
} //vector subtract

Vec2 Vec2::Smult(double scalar){
    Vec2 product;
    product.x = x * scalar;
    product.y = y * scalar;
    return product;
} //Scalar Multiplication

Vec2 Vec2::Scross(double scalar){
    Vec2 product;
    product.x = y * -scalar;
    product.y = x * scalar;
    return product;
} //Scalar Multiplication