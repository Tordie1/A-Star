#include "A-Star.hpp"
#include <stack>
#include <iostream>

// Recursive backtracking algorithm
void aStar::generateMaze(cell* start) {
	cell* current = start;
	std::stack<cell*> cellStack;

	while (true) {
		std::vector<cell*> unvisitedNeighbors;
		for (cell* neighbor : current->neighbors) {
			if (neighbor->neighbors.empty()) {
				unvisitedNeighbors.push_back(neighbor);
			}
		}
		std::cout << "Current cell: (" << current->pos.x << ", " << current->pos.y << "), Unvisited neighbors: " << unvisitedNeighbors.size() << std::endl;
		if (!unvisitedNeighbors.empty()) {
			cell* next = unvisitedNeighbors[rand() % unvisitedNeighbors.size()];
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

void aStar::findBestPath(cell* start, cell* end) {
	openSet.push_back(start);
}