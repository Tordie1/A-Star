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
	cell* previous = NULL;
	cell(std::vector<cell*>&& neighbors_, vector2 pos_) : neighbors(std::move(neighbors_)), pos(pos_) {}
};

class aStar {
private:
	std::vector<std::vector<float>> gScore;
	std::vector<std::vector<float>> fScore;
	std::vector<cell*> openSet;
	std::vector<cell*> closedSet;
public:
	std::vector<std::vector<cell*>> cells;
	aStar(unsigned int width, unsigned int height) :
		cells(height, std::vector<cell*>(width)),
		gScore(height, std::vector<float>(width, std::numeric_limits<float>::max())),
		fScore(height, std::vector<float>(width, std::numeric_limits<float>::max()))
	{
		// Initialize cells first
		for (unsigned int y = 0; y < height; y++) {
			for (unsigned int x = 0; x < width; x++) {
				cells[x][y] = new cell(std::vector<cell*>(), vector2(static_cast<float>(x), static_cast<float>(y)));
			}
		}
		// Then the neighbors
		for (unsigned int y = 0; y < height ; y++) {
			for (unsigned int x = 0; x < width; x++) {
				std::vector<cell*> neighbors;
				if (x == 0) {
					neighbors.push_back(cells[x + 1][y]);
				}
				else if (x < width - 1) {
					neighbors.push_back(cells[x - 1][y]);
					neighbors.push_back(cells[x + 1][y]);
				}
				else {
					neighbors.push_back(cells[x - 1][y]);
				}

				if (y == 0) {
					neighbors.push_back(cells[x][y + 1]);
				}
				else if (y < height - 1) {
					neighbors.push_back(cells[x][y - 1]);
					neighbors.push_back(cells[x][y + 1]);
				}
				else {
					neighbors.push_back(cells[x][y - 1]);
				}
				cells[x][y]->neighbors = std::move(neighbors);
			}
		}
	}
	void findBestPath(cell* start, cell* end) {
		openSet.push_back(start);

	}
};