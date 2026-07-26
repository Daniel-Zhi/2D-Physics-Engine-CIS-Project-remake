#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "iostream"
#include "World.h"

int main() {
    // This creates the window
    sf::RenderWindow window(sf::VideoMode(2000, 1200), "2D-Physic-Engine");
    window.setFramerateLimit(60);
    World W1;
    Vec2 loc0(1000, 1200);
    Entity* floor = new Entity(loc0, 0.5, 0, 2000, 40);
    Vec2 loc1(200, 200);
    Entity* E1 = new Entity(loc1, 0.5, 10, 20 ,20);
    Vec2 loc2(224, 218);
    Entity* E2= new Entity(loc2, 0.5, 10, 30, 20);

    W1.addBody(floor);

    W1.addBody(E1);
    W1.addBody(E2);
    // This "Game Loop" keeps the program running until you close it
    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed){
                window.close();
            }
        }

        W1.step();

        window.clear();
        W1.draw(window);
        window.display();
    }

    return 0;
}