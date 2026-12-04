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

struct cell {
	vector2 pos;
	std::vector<cell*> neighbors;
	cell(std::vector<cell*>&& neighbors_, vector2 pos_) : neighbors(std::move(neighbors_)), pos(pos_) {}
};

class aStar {
private:
	std::vector<std::vector<float>> gScore;
	std::vector<std::vector<float>> fScore;
	std::vector<std::vector<cell*>> cameFrom;
	std::vector<cell*> openSet;
	std::vector<cell*> closedSet;
	void generateMaze(cell* start);

public:
	std::vector<std::vector<cell*>> cells;
	std::vector<cell*> getPossibleNeighbors(cell* c) const;
	aStar(unsigned int width, unsigned int height) :
		cells(width, std::vector<cell*>(height)),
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
	void findBestPath(cell* start, cell* end);
};