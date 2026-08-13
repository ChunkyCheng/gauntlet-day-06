#include <iostream>
#include <string>
#include <vector>
#include "Grid.hpp"

static bool	parse(std::vector<Cell>& toCheck, char* argv[])
{
	try
	{
		for (size_t i = 2; argv[i]; i += 2)
		{
			size_t	pos;
			
			int	x = std::stoi(argv[i], &pos);
			if (argv[i][pos] != '\0')
				throw (std::invalid_argument("stoi"));
			int y = std::stoi(argv[i + 1], &pos);
			if (argv[i + 1][pos] != '\0')
				throw (std::invalid_argument("stoi"));
			toCheck.push_back({x, y});
		}
	}
	catch (std::invalid_argument& e)
	{
		std::cerr << "Error: " << e.what() << " invalid argument" << std::endl;
		return (false);
	}
	catch (std::out_of_range& e)
	{
		std::cerr << "Error: " << e.what() << " out of range" << std::endl;
		return (false);
	}
	return (true);
}

int	main(int argc, char* argv[])
{
	if (argc < 4 || argc % 2 != 0)
	{
		std::cerr << "Usage: " << argv[0] << " <map> <x> <y> [<x> <y> ...]" << std::endl;
		return (1);
	}
	Grid				grid = Grid::load(argv[1]);
	std::vector<Cell>	toCheck;
	
	if (grid.map().size() == 0 || !parse(toCheck, argv))
		return (1);
	std::cout << grid;
	std::cout << "start S = " << grid.start() << "\n";	
	std::cout << "goal  G = " << grid.goal() << "\n";
	for (const auto& cell : toCheck)
	{
		std::cout << "neighbours" << cell << ":";
		auto neighbours = grid.neighbours(cell);
		for (const auto& neighbour : neighbours)
			std::cout << " " << neighbour;
		std::cout << "\n";
	}
}
