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
    MyShape(const Texture& texture, Color& color); //modify texture and color
    ~MyShape();

    virtual double calInertia(double) const = 0;

    Texture getTexture();
    Color getColor();



};

class Rectangle : private MyShape{
    private:
    RectangleShape rect;
    double l;
    double w;

    public:
    Rectangle();
    Rectangle(double, double);
    ~Rectangle();
    double calInertia(double) override;

};


#endif