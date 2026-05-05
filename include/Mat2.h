//the class that does basic operations between vectors and matrixs
//the math file for matrixs
#ifndef MATRIX_H
#define MATRIX_H

#include <SFML/Graphics.hpp>
#include "Vec2.h"

using namespace sf;

class Mat2{
    public:
    double a;
    double b;
    double c;
    double d;
    
    Mat2();
    Mat2(double a,double b,double c, double d);
    Mat2(double angle); //create matrix with angle
    void transpose();  //transpose the matrix
    Vec2 multiplyVec(Vec2 v); 

};


#endif