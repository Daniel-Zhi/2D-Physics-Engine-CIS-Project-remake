//the class that does basic operations between vectors
//the math file for vectors
#ifndef VEC2_H
#define VEC2_H

#include <SFML/Graphics.hpp>

using namespace sf;

class Vec2{
    public:
    double x;
    double y;

    Vec2();
    Vec2(double x,double y);
    double magnitude();
    double dot(Vec2 v); //dot product
    double cross(Vec2 v); //cross product
    Vec2 add(Vec2 v); //vector addition
    Vec2 subtract(const Vec2 v); //vector subtract
    Vec2 Smult(double scalar); //Scalar Multiplication
    Vec2 Sdiv(double scalar); //Scalar Division



};


#endif