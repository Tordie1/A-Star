#include <SFML/Graphics.hpp>
#include <iostream>
#include "A-Star.hpp"
#include <unordered_set>

const unsigned int width = 256;
const unsigned int height = 144;
const unsigned int scale = 6;

const unsigned int maxFramerate = 180;
const unsigned int stepsPerFrame = 16;

bool isFullscreen = false;
sf::Vector2u lastSize;

std::vector<std::vector<sf::Vertex>> lines;
std::vector<std::vector<sf::Vertex>> path;

int waitTime = 0;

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
                        sf::Vertex{ sf::Vector2f(c->pos.x + 1.f, c->pos.y + 1.f), sf::Color::White },
                        sf::Vertex{ sf::Vector2f(c->pos.x + 1.f, c->pos.y), sf::Color::White } });
                }
                if (static_cast<int>(diff.y) == 1) {
                    lines.push_back({
                        sf::Vertex{ sf::Vector2f(c->pos.x + 1.0f, c->pos.y + 1.f), sf::Color::White },
                        sf::Vertex{ sf::Vector2f(c->pos.x, c->pos.y + 1.f), sf::Color::White } });
                }
            }
        }
    }
}

static void reconstructPath(aStar& astar, cell* current) {
	std::unordered_set<cell*> visited;

    while (current != nullptr) {
        if (!visited.insert(current).second) {
            break;
        }

        cell* cameFrom = astar.cameFrom[static_cast<int>(current->pos.x)][static_cast<int>(current->pos.y)];

        if (cameFrom == nullptr) {
            break;
        }

        path.push_back({
            sf::Vertex{ sf::Vector2f(current->pos.x + 0.5f, current->pos.y + 0.5f), sf::Color::Green },
            sf::Vertex{ sf::Vector2f(cameFrom->pos.x + 0.5f, cameFrom->pos.y + 0.5f), sf::Color::Green }
        });

        current = cameFrom;
    }
}

static void drawMaze(sf::RenderWindow& window, aStar& astar) {
    sf::RectangleShape point({0.f, 1.f});
    point.setOrigin(point.getGeometricCenter());
    window.clear(sf::Color::Black);
    /*for (const auto& row : astar.cells) {
        for (const auto& c : row) {
            if (c->state == UNDEFINED) {
                continue;
            }
            point.setPosition({ c->pos.x + 0.5f, c->pos.y + 0.5f });
			if (c->state == OPEN) {
				point.setFillColor(sf::Color::Blue);
			}
			else {
				point.setFillColor(sf::Color::Red);
			}
            window.draw(point);
        }
    }*/
    for (const auto& line : lines) {
        window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
    }

    path.clear();
	reconstructPath(astar, astar.current);
	for (const auto& line : path) {
		window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
	}

    window.display();
}

int main() {
	aStar astar(width, height);
    optimizeMazeGraphics(astar);

    // Graphics, the A* algorithm will be tied directly to the graphics
    sf::RenderWindow window(sf::VideoMode({ width * scale, height * scale }), "A*");
    window.setFramerateLimit(maxFramerate);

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

            if (event->is<sf::Event::KeyPressed>()) {
                const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
				// Toggle fullscreen on F11
                if (keyPressed->code == sf::Keyboard::Key::F11) {
                    if (isFullscreen) {
                        sf::VideoMode mode(windowedSize);
                        window.create(mode, "A*", sf::State::Windowed);
                    }
                    else {
                        windowedSize = window.getSize();
                        sf::VideoMode mode = sf::VideoMode::getDesktopMode();
                        window.create(mode, "A*", sf::State::Fullscreen);
                    }
                    window.setFramerateLimit(maxFramerate);
                    window.setView(view);
                    isFullscreen = !isFullscreen;
                }
            }
        }
        for (int i = 0; i < stepsPerFrame; i++) {
            if (waitTime > 0) {
                if (waitTime == 1 && pathFound) {
                    astar.reset();
                    pathFound = false;
                    astar.start(astar.cells[0][0], astar.cells[width - 1][height - 1]);
                    lines.clear();
                    path.clear();
                    optimizeMazeGraphics(astar);
                }
                waitTime--;
            }
            else if (!pathFound) {
                pathFound = astar.iterateAlgorithm() == 1;
            }
            else {
                waitTime = (maxFramerate * stepsPerFrame);
            }
        }
        drawMaze(window, astar);
    }
    return 0;
}