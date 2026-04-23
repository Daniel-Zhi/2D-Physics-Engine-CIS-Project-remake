//this file will be the file to store characteristics of an object (geometric wise)
//to start with, I am going to only write a rectangle in the collider class

#ifndef MYSHAPE_H
#define MYSHAPE_H

#include <SFML/Graphics.hpp>

using namespace sf;

class MyShape{
    protected:
    Texture t;
    Color c;

    public:
    MyShape(); //Texture, Color eta
    MyShape(Texture texture, Color color); //modify texture and color
    ~MyShape();
    Texture getTexture();
    Color getColor();



};

class Rectangle : private MyShape{
    private:
    int l;
    int w;

    public:
    Rectangle();
    Rectangle(int length, int width);
    ~Rectangle();

};


#endif