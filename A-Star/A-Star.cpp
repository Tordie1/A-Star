#include "A-Star.hpp"
#include <stack>
#include <iostream>
#include <random>

// Recursive backtracking algorithm
void aStar::generateMaze(cell* start) {
	cell* current = start;
	std::stack<cell*> cellStack;

	std::random_device rd;
	std::mt19937 gen(rd());

	while (true) {
		std::vector<cell*> unvisitedNeighbors;
		int x = static_cast<int>(current->pos.x);
		int y = static_cast<int>(current->pos.y);

		std::vector<cell*> possibleNeighbors = getPossibleNeighbors(current);

		for (cell* neighbor : possibleNeighbors) {
			if (neighbor->neighbors.empty()) {
				unvisitedNeighbors.push_back(neighbor);
			}
		}
		if (!unvisitedNeighbors.empty()) {
			std::uniform_int_distribution<std::size_t> dist(0, unvisitedNeighbors.size() - 1);
			cell* next = unvisitedNeighbors[dist(gen)];
			cellStack.push(current);
			current->neighbors.push_back(next);
			next->neighbors.push_back(current);
			current = next;
		}
		else if (!cellStack.empty()) {
			current = cellStack.top();
			cellStack.pop();
		}
		else {
			break;
		}
	}
}

std::vector<cell*> aStar::getPossibleNeighbors(cell* c) const {
	std::vector<cell*> possibleNeighbors;
	int x = static_cast<int>(c->pos.x);
	int y = static_cast<int>(c->pos.y);
	std::vector<cell*> possiblNeighbors;
	if (x == 0) {
		possibleNeighbors.push_back(cells[x + 1][y]);
	}
	else if (x < cells.size() - 1) {
		possibleNeighbors.push_back(cells[x - 1][y]);
		possibleNeighbors.push_back(cells[x + 1][y]);
	}
	else {
		possibleNeighbors.push_back(cells[x - 1][y]);
	}

	if (y == 0) {
		possibleNeighbors.push_back(cells[x][y + 1]);
	}
	else if (y < cells[0].size() - 1) {
		possibleNeighbors.push_back(cells[x][y - 1]);
		possibleNeighbors.push_back(cells[x][y + 1]);
	}
	else {
		possibleNeighbors.push_back(cells[x][y - 1]);
	}
	return possibleNeighbors;
}

void aStar::findBestPath(cell* start, cell* end) {
	openSet.push_back(start);
}