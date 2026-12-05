#include <SFML/Graphics.hpp>
#include <iostream>
#include "A-Star.hpp"

const unsigned int height = 18;
const unsigned int width = 32;
const unsigned int scale = 24;

bool isFullscreen = false;
sf::Vector2u lastSize;

std::vector<std::vector<sf::Vertex>> lines;

static void optimizeMazeGraphics(aStar& astar) {
	for (const auto& row : astar.cells) {
		for (const auto& c : row) {
			std::vector<cell*> possibleNeighbors = astar.getPossibleNeighbors(c);
			for (unsigned int n = 0; n < possibleNeighbors.size(); n++) {
				cell* neighbor = possibleNeighbors[n];
                // If not a neighbor, draw a line between the two cells
                if (std::find(c->neighbors.begin(), c->neighbors.end(), neighbor) != c->neighbors.end()) {
                    continue;
                }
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

static void drawMaze(sf::RenderWindow& window, aStar& astar) {
    sf::CircleShape point(0.25f, 16);
    point.setOrigin(point.getGeometricCenter());
    point.setFillColor(sf::Color::Green);
    window.clear(sf::Color::Black);
    for (const auto& row : astar.cells) {
        for (const auto& c : row) {
            point.setPosition({ c->pos.x + 0.5f, c->pos.y + 0.5f });
            window.draw(point);
        }
    }
    for (const auto& line : lines) {
        window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
    }

    window.display();
}

int main() {
	aStar astar(width, height);
    optimizeMazeGraphics(astar);

    // Graphics, the A* algorithm will be tied directly to the graphics
    sf::RenderWindow window(sf::VideoMode({ width * scale, height * scale }), "A*");
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({ 0.f, 0.f }, { static_cast<float>(width), static_cast<float>(height) }));
    window.setView(view);

    sf::Image icon;
    if (icon.loadFromFile("icon.png")) {
        window.setIcon(icon.getSize(), icon.getPixelsPtr());
    }

	astar.start(astar.cells[0][0], astar.cells[width - 1][height - 1]);

	bool pathFound = false;

    sf::Vector2u windowedSize;

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            /* holy moly fullscreening in sfml is stupid
            if (event->is<sf::Event::KeyPressed>()) {
                const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
                if (keyPressed->code == sf::Keyboard::Key::F11) {
                    isFullscreen = !isFullscreen;

                    window.close();

                    if (isFullscreen) {
                        windowedSize = window.getSize();
                        sf::VideoMode mode = sf::VideoMode::getDesktopMode();
                        window.create(mode, "Fullscreen Mode", sf::State::Fullscreen);
                    }
                    else {
                        sf::VideoMode mode(windowedSize);
                        window.create(mode, "Windowed Mode", sf::State::Windowed);
                    }
                }
            }*/
        }
        if (astar.iterateAlgorithm() == 1) {
            pathFound = true;
        }
        if (pathFound == false) {
            astar.iterateAlgorithm();
        }
        drawMaze(window, astar);
    }
    return 0;
}