#pragma once

#include <string>
#include <vector>
#include <iostream>

struct	Cell
{
	int	x;
	int	y;
};

class	Grid
{
	private:
		Grid(void);
	public:
		Grid(const Grid& other) = default;
		Grid&	operator=(const Grid& other) = default;
		~Grid(void);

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
