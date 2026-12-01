#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>

const unsigned int scale = 24;

static void graphicsThread() {
    sf::RenderWindow window(sf::VideoMode({ 32 * scale, 32 * scale }), "A*");
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({ 0.f, 0.f }, { 32.f, 32.f }));
    window.setView(view);

    sf::RectangleShape pixelRect({ 1.f, 1.f });
    pixelRect.setFillColor(sf::Color::Green);

    sf::Image icon;
    if (icon.loadFromFile("icon.png")) {
        window.setIcon(icon.getSize(), icon.getPixelsPtr());
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);

        window.display();
    }
}

int main() {
	std::thread graphics(graphicsThread);
	graphics.join();
    return 0;
}