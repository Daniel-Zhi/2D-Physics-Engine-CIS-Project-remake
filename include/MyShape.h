//this file will be the file to store characteristics of an object (geometric wise)
//to start with, I am going to only write a rectangle in the collider class

#ifndef MYSHAPE_H
#define MYSHAPE_H

#include <SFML/Graphics.hpp>
#include "Rigid_Body.h"

using namespace sf;

class MyShape{
    protected:
    Texture t;
    Color c;

    public:
    MyShape(); //Texture, Color eta
    virtual ~MyShape();

    virtual double calInertia(double) const = 0;

    virtual void updatePosition(Vec2) = 0;
    virtual void updateRotation(double) = 0;

    Texture getTexture();
    Color getColor();
    virtual const Shape& getShape() const = 0;

};

class Rectangle : public MyShape{
    public:
    RectangleShape rect;
    double l;
    double w;

    Rectangle();
    Rectangle(double, double);
    ~Rectangle();
    double calInertia(double) const override;
    void updatePosition(Vec2);
    void updateRotation(double);
    const RectangleShape& getShape() const override;
};


#endif