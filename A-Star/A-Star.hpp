#include <vector>

class cell {
public:
	std::vector<cell*> neighbors;
	cell(std::vector<cell*>&& neighbors_) : neighbors(std::move(neighbors_)) {}
};

class aStar {
private:
	std::vector<std::vector<cell*>> cells;
	std::vector<std::vector<float>> gScore;
	std::vector<std::vector<float>> fScore;
	std::vector<cell*> openSet;
	std::vector<cell*> closedSet;
public:
	aStar(int width, int height) :
		cells(height, std::vector<cell*>(width)),
		gScore(height, std::vector<float>(width, std::numeric_limits<float>::max())),
		fScore(height, std::vector<float>(width, std::numeric_limits<float>::max()))
	{
		for (int y = 0; y < height - 1; y++) {
			for (int x = 0; x < width - 1; x++) {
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
				cells[y][x] = new cell(std::move(neighbors));
				
			}
		}
	}
	void findBestPath(cell* start, cell* end) {
		
	}
};