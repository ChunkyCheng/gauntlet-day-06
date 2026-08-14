#include <iostream>
#include <string>
#include <vector>
#include "Grid.hpp"

static int	manhattanDist(Cell a, Cell b)
{
	return (std::abs(b.x - a.x) + std::abs(b.y - a.y));
}

int	main(int argc, char* argv[])
{
	if (argc != 2)
	{
		std::cerr << "Usage: " << argv[0] << " <map>" << std::endl;
		return (1);
	}
	Grid				grid = Grid::load(argv[1]);
	
	if (grid.map().size() == 0)
		return (1);
	std::vector<Cell>	path = grid.astar(manhattanDist);
	if (path.size() == 0)
		std::cout << "no path" << std::endl;
	else
	{
		std::cout << grid;
		std::cout << "path length: " << path.size() - 1 << std::endl;
	}
}
