#include "Grid.hpp"
#include <iostream>
#include <fstream>

Grid::Grid(void)
{
}

Grid::~Grid(void)
{
}

Grid	Grid::load(const std::string& path)
{
	Grid			grid;
	std::fstream	infile(path, std::ios::in);

	if (!infile.is_open())
	{
		std::cerr << "Unable to open " << path << std::endl;
		return (grid);
	}

	std::string	line;
	while (std::getline(infile, line))
		grid.m_map.push_back(line);
	return (grid);
}

bool	Grid::inBounds(Cell c) const
{
	if (c.x < 0 || c.y < 0 || c.y >= (int)m_map.size() || c.x >= (int)m_map[c.y].size())
		return (false);
	return (true);
}

bool	Grid::isOpen(Cell c) const
{
	if (inBounds(c) && at(c) != '#')
		return (true);
	return (false);
}

std::vector<Cell>	Grid::neighbours(Cell c) const
{
	std::vector<Cell>	walkable;

	if (isOpen({c.x + 1, c.y})) walkable.push_back({c.x + 1, c.y});
	if (isOpen({c.x - 1, c.y})) walkable.push_back({c.x - 1, c.y});
	if (isOpen({c.x, c.y + 1})) walkable.push_back({c.x, c.y + 1});
	if (isOpen({c.x, c.y - 1})) walkable.push_back({c.x, c.y - 1});
	return (walkable);
}

Cell	Grid::start(void) const { return (find('S')); }

Cell	Grid::goal(void) const { return (find('G')); }

//O(n)
Cell	Grid::find(char target) const
{
	for (int y = 0; y < (int)m_map.size(); ++y)
	{
		for (int x = 0; x < (int)m_map[y].length(); ++x)
		{
			if (at({x, y}) == target)
				return {x, y};
		}
	}
	return {-1, -1};
}

char	Grid::at(Cell c) const { return (m_map[c.y][c.x]); }

const std::vector<std::string>&	Grid::map(void) const { return (m_map); }

std::ostream&	operator<<(std::ostream& os, const Grid& obj)
{
	const auto& map = obj.map();
	for (const auto& line : map)
	{
		for (const auto& cell : line)
			os << cell;
		os << "\n";
	}
	return (os);
}

std::ostream&	operator<<(std::ostream& os, const Cell& obj)
{
	os << "(" << obj.x << "," << obj.y << ")";
	return (os);
}
