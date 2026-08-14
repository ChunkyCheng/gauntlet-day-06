#include "Grid.hpp"
#include <iostream>
#include <fstream>
#include <queue>

Grid::Grid(void)
{
}

Grid::~Grid(void)
{
}

//O(Elog V) if h just returns 0 (Dijkstra)
std::vector<Cell>	Grid::astar(int (*h)(Cell, Cell))
{
	Cell												start = this->start();
	Cell												goal = this->goal();
	std::priority_queue<Node, std::vector<Node>, ByF>	openSet;
	std::map<Cell, Cell>								cameFrom;
	std::map<Cell, int>									g;

	g[start] = 0;
	openSet.push({start, h(start, goal)});
	while (!openSet.empty())
	{
		Node current = openSet.top();
		
		openSet.pop();
		if (current.cell == goal)
			return  (reconstruct(cameFrom, goal));
		for (const auto& nb : neighbours(current.cell))
		{
			int	tentativeG = g[current.cell] + 1;
			
			if (!g.count(nb) || tentativeG < g.at(nb))
			{
				g[nb] = tentativeG;
				cameFrom[nb] = current.cell;
				openSet.push({nb, tentativeG + h(nb, goal)});
			}
		}
	}
	return {};
}

std::vector<Cell>	Grid::reconstruct(const std::map<Cell, Cell>& cameFrom, Cell goal)
{
	Cell				start = this->start();
	std::vector<Cell>	path;

	path.push_back(goal);
	while (path.back() != start)
	{
		if (path.back() != goal)
			m_map[path.back().y][path.back().x] = '*';
		path.push_back(cameFrom.at(path.back()));
	}

	return (path);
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
