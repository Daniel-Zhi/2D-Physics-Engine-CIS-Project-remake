#include <SFML/Graphics.hpp>
#include "World.h"


int main() {
    // This creates the window
    sf::RenderWindow window(sf::VideoMode(800, 600), "2D-Physic-Engine");
    
    // This "Game Loop" keeps the program running until you close it
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        window.display();
    }

    return 0;
}