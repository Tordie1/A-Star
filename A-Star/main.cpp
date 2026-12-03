#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include "A-Star.hpp"

const unsigned int height = 32;
const unsigned int width = 32;
const unsigned int scale = 24;

static void graphicsThread(aStar astar) {
    sf::RenderWindow window(sf::VideoMode({ width * scale, height * scale }), "A*");
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({0.f, 0.f}, { static_cast<float>(width), static_cast<float>(height) }));
    window.setView(view);

    sf::CircleShape point(0.25f, 16);
    point.setOrigin(point.getGeometricCenter());
    point.setFillColor(sf::Color::Green);

    std::array line = {
        sf::Vertex{sf::Vector2f(0.f, 0.f), sf::Color::Green},
        sf::Vertex{sf::Vector2f(0.f, 0.f), sf::Color::Green}
    };

    sf::Image icon;
    if (icon.loadFromFile("icon.png")) {
        window.setIcon(icon.getSize(), icon.getPixelsPtr());
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            window.clear(sf::Color::Black);
        }
		for (const auto& row : astar.cells) {
			for (const auto& c : row) {
				if (c) {
					point.setPosition({c->pos.x + 0.5f, c->pos.y + 0.5f});
					window.draw(point);
                    line[0].position = { c->pos.x + 0.5f, c->pos.y + 0.5f };
                    for (unsigned int n = 0; n < c->neighbors.size(); n++) {
                        vector2 nPos = c->neighbors[n]->pos;
						vector2 midPoint = (c->pos + nPos) * 0.5f;
                        line[1].position = { midPoint.x + 0.5f, midPoint.y + 0.5f };
                        window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
                    }
				}
			}
        }

        window.display();
    }
}

int main() {
	aStar astar(width, height);
    std::thread graphics(graphicsThread, astar);
	graphics.join();
    return 0;
}