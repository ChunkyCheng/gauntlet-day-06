#pragma once

#include <string>
#include <vector>
#include <map>
#include <iostream>

struct	Cell
{
	int	x;
	int	y;

	bool	operator==(const Cell& other) const { return (x == other.x && y == other.y); }
	bool	operator!=(const Cell& other) const { return (x != other.x || y != other.y); }
	bool	operator<(const Cell& other) const { return ((y == other.y) ? x < other.x : y < other.y); }
};

struct	Node
{
	Cell	cell;
	int		f;
};

struct ByF
{
	bool	operator()(const Node& a, const Node& b) { return (a.f > b.f); }
};

class	Grid
{
	private:
		Grid(void);
	public:
		Grid(const Grid& other) = default;
		Grid&	operator=(const Grid& other) = default;
		~Grid(void);

		std::vector<Cell>	astar(int (*h)(Cell, Cell));
		std::vector<Cell>	reconstruct(const std::map<Cell, Cell>& cameFrom, Cell goal);

		static Grid			load(const std::string& path);
		bool				inBounds(Cell c) const;
		bool				isOpen(Cell c) const;
		std::vector<Cell>	neighbours(Cell c) const;
		Cell				start(void) const;
		Cell				goal(void)  const;

		const std::vector<std::string>&	map(void) const;
	
	private:
		char	at(Cell c) const;
		Cell	find(char target) const;

		std::vector<std::string>	m_map;
};

std::ostream&	operator<<(std::ostream& os, const Cell& obj);
std::ostream&	operator<<(std::ostream& os, const Grid& obj);
