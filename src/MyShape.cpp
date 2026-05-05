#include "MyShape.h"

//Shape class:

MyShape::MyShape(){
} //Texture, Color eta

MyShape::MyShape(Texture texture, Color color){
} //modify texture and color

MyShape::~MyShape(){
}

Texture MyShape::getTexture(){
    return {};
}

Color MyShape::getColor(){
    return {};
}


//Rectangle class:


Rectangle::Rectangle(){
    
}
Rectangle::Rectangle(double length, double width) : l = length, w = width{
    rect.setSize(Vector2f(length, width));
    rect.setOrigin(length / 2, h / 2);
    rect.setFillColor(Color::Green);
}
Rectangle::~Rectangle(){
    
}

double Rectangle::calInertia const (double mass){
    return mass * (l * l + w * w) / 12;
}