#include <SFML/Graphics.hpp>

int main() {
    // Create a 1000x700 window
    sf::RenderWindow window(sf::VideoMode({1000, 700}), "SFML 3 Window Test (1000x700)");
    window.setFramerateLimit(60);

    // Create a test shape to verify graphics rendering
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);
    shape.setOrigin({100.f, 100.f});
    shape.setPosition({500.f, 350.f}); // Center of 1000x700

    // Main loop
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        // Clear, draw, and display
        window.clear(sf::Color(30, 30, 30)); // Dark gray background
        window.draw(shape);
        window.display();
    }

    return 0;
}