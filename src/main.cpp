#include <SFML/Graphics.hpp>

int main() {
    // This creates the window
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Works!");
    
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    // This "Game Loop" keeps the program running until you close it
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        window.draw(shape);
        window.display();
    }

    return 0;
}