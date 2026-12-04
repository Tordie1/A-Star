#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include "A-Star.hpp"

const unsigned int height = 9;
const unsigned int width = 16;
const unsigned int scale = 48;

std::vector<std::vector<sf::Vertex>> lines;

static void optimizeMazeGraphics(aStar& astar) {
	for (const auto& row : astar.cells) {
		for (const auto& c : row) {
			if (c) {
				std::vector<cell*> possibleNeighbors = astar.getPossibleNeighbors(c);
				for (unsigned int n = 0; n < possibleNeighbors.size(); n++) {
					cell* neighbor = possibleNeighbors[n];
                    // If not a neighbor, draw a line between the two cells
					if (std::find(c->neighbors.begin(), c->neighbors.end(), neighbor) == c->neighbors.end()) {
                        vector2 diff = neighbor->pos - c->pos;
                        // Only do one of each axis to avoid duplicates
                        if (static_cast<int>(diff.x) == 1) {
                            lines.push_back({
                                sf::Vertex{ sf::Vector2f(c->pos.x + 1.f, c->pos.y + 1.f), sf::Color::Green },
                                sf::Vertex{ sf::Vector2f(c->pos.x + 1.f, c->pos.y), sf::Color::Green }});
                        }
                        if (static_cast<int>(diff.y) == 1) {
                            lines.push_back({
                                sf::Vertex{ sf::Vector2f(c->pos.x + 1.0f, c->pos.y + 1.f), sf::Color::Green },
                                sf::Vertex{ sf::Vector2f(c->pos.x, c->pos.y + 1.f), sf::Color::Green }});
                        }
					}
				}
			}
		}
	}
}

static void graphicsThread(aStar astar) {
    sf::RenderWindow window(sf::VideoMode({ width * scale, height * scale }), "A*");
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({ 0.f, 0.f }, { static_cast<float>(width), static_cast<float>(height) }));
    window.setView(view);

    sf::CircleShape point(0.25f, 16);
    point.setOrigin(point.getGeometricCenter());
    point.setFillColor(sf::Color::Green);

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
                point.setPosition({c->pos.x + 0.5f, c->pos.y + 0.5f});
                window.draw(point);
            }
        }
		for (const auto& line : lines) {
			window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
		}

        window.display();
    }
}

int main() {
	aStar astar(width, height);
    optimizeMazeGraphics(astar);
    std::thread graphics(graphicsThread, astar);
	graphics.join();
    return 0;
}