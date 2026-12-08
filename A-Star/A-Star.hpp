#pragma once

#include <vector>
#include <cmath>

struct vector2 {
	float x;
	float y;

	vector2(float x_, float y_) : x(x_), y(y_) {}

	vector2 operator+(const vector2& other) const {
		return vector2(x + other.x, y + other.y);
	}

	vector2 operator-(const vector2& other) const {
		return vector2(x - other.x, y - other.y);
	}

	vector2 operator*(float scalar) const {
		return vector2(x * scalar, y * scalar);
	}

	vector2 operator/(float scalar) const {
		return vector2(x / scalar, y / scalar);
	}

	float magnitude() const {
		return std::sqrt(x * x + y * y);
	}
};

enum cellState {
	UNDEFINED,
	OPEN,
	CLOSED
};

struct cell {
	vector2 pos;
	std::vector<cell*> neighbors;
	cellState state = UNDEFINED;
	cell(std::vector<cell*>&& neighbors_, vector2 pos_) : neighbors(std::move(neighbors_)), pos(pos_) {}
};

class aStar {
private:
	std::vector<std::vector<float>> gScore;
	std::vector<std::vector<float>> fScore;
	std::vector<cell*> openSet;
	std::vector<cell*> closedSet;
	float g(cell* c);
	float h(cell* c);
	float f(cell* c);
	float tentative = 0;
	void generateMaze(cell* start);

public:
	std::vector<std::vector<cell*>> cameFrom;
	std::vector<std::vector<cell*>> cells;
	cell* current = nullptr;
	std::vector<cell*> getPossibleNeighbors(cell* c) const;
	cell* startCell = nullptr;
	cell* endCell = nullptr;
	aStar(unsigned int width, unsigned int height) :
		cells(width, std::vector<cell*>(height)),
		cameFrom(width, std::vector<cell*>(height, nullptr)),
		gScore(width, std::vector<float>(height, std::numeric_limits<float>::max())),
		fScore(width, std::vector<float>(height, std::numeric_limits<float>::max()))
	{
		for (unsigned int x = 0; x < width; x++) {
			for (unsigned int y = 0; y < height; y++) {
				cells[x][y] = new cell(std::vector<cell*>(), vector2(static_cast<float>(x), static_cast<float>(y)));
			}
		}
		generateMaze(cells[0][0]);
	}
	void start(cell* startCell_, cell* endCell_);
	int iterateAlgorithm();
	void reset() {
		gScore = std::vector<std::vector<float>>(gScore.size(), std::vector<float>(gScore[0].size(), std::numeric_limits<float>::max()));
		fScore = std::vector<std::vector<float>>(fScore.size(), std::vector<float>(fScore[0].size(), std::numeric_limits<float>::max()));
		cell* current = nullptr;
		cell* startCell = nullptr;
		cell* endCell = nullptr;
		openSet.clear();
		closedSet.clear();
		for (auto& row : cameFrom) {
			std::fill(row.begin(), row.end(), nullptr);
		}
		for (auto& row : cells) {
			for (auto& c : row) {
				c->state = UNDEFINED;
				c->neighbors.clear();
			}
		}
		generateMaze(cells[0][0]);

	}
};