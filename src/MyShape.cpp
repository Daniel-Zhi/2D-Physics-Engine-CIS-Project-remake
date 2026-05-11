#include "MyShape.h"

//Shape class:

MyShape::MyShape(){
} //Texture, Color eta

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
    l = 1;
    w = 1;
    rect.setSize(Vector2f(l, w));
    rect.setOrigin(l / 2, w / 2);
    rect.setFillColor(Color::Green);
}

Rectangle::Rectangle(double length, double width) : l(length), w(width) {
    rect.setSize(Vector2f(l, w));
    rect.setOrigin(static_cast<float>(l / 2), static_cast<float>(w / 2));
    rect.setFillColor(Color::Green);
}

Rectangle::~Rectangle(){
}

double Rectangle::calInertia (double mass) const{
    return mass * (l * l + w * w) / 12;
}

void Rectangle::updatePosition(Vec2 location){
    rect.setPosition(static_cast<float>(location.x), static_cast<float>(location.y));
}

void Rectangle::updateRotation(double angularDisplacement){
    rect.setRotation(static_cast<float>(angularDisplacement * 180 / myMath::Pi));
}

const RectangleShape& Rectangle::getShape() const{
    return rect;
}