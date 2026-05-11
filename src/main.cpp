#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "iostream"

int main() {
    // This creates the window
    sf::RenderWindow window(sf::VideoMode(800, 600), "2D-Physic-Engine");
    window.setFramerateLimit(60);
    Vec2 location1(400,300);
    Vec2 force(100 , 0);
    Entity E1(location1, 30, 40, 60);
    
    // This "Game Loop" keeps the program running until you close it
    while (window.isOpen()) {
        sf::Event event;
        E1.RB->addnforce(force);
        E1.update();
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed){
                window.close();
            }
        }

        window.clear();
        window.draw(E1.S->getShape());
        window.display();
    }

    return 0;
}