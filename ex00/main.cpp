#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

//O(log n)
static int	binarySearch(const std::vector<int>& v, int target)
{
	int	min = 0;
	int	max = v.size();

	while (min < max)
	{
		int	mid = min + (max - min) / 2;

		if (v[mid] == target)
			return (mid);
		if (v[mid] < target)
			min = mid + 1;
		else
			max = mid;
	}
	return (-1);
}

static bool	parse(std::vector<int>& numbers, int& target, char* argv[])
{
	try
	{
		size_t	pos;

		target = std::stoi(argv[1], &pos);
		if (argv[1][pos] != '\0')
			throw (std::invalid_argument("stoi"));
		for (size_t i = 2; argv[i]; ++i)
		{
			numbers.push_back(std::stoi(argv[i], &pos));
			if (argv[i][pos] != '\0')
				throw (std::invalid_argument("stoi"));
		}
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "Error: " << e.what() << " invalid argument" << std::endl;
		return (false);
	}
	catch (const std::out_of_range& e)
	{
		std::cerr << "Error: " << e.what() << " out of range" << std::endl;
		return (false);
	}
	return (true);
}

int	main(int argc, char* argv[])
{
	std::vector<int>	numbers;
	int					target;

	if (argc < 2)
	{
		std::cerr << "Usage: " << argv[0] << " <target> <numbers...>" << std::endl;
		return (1);
	}
	if (!parse(numbers, target, argv))
		return (1);	
	std::sort(numbers.begin(), numbers.end());
	std::cout << "sorted asc: ";
	for (const auto& number : numbers)
		std::cout << " " << number;
	std::cout << "\n";
	
	std::sort(numbers.begin(), numbers.end(), [](int a, int b) { return (b < a); } );
	std::cout << "sorted desc:";
	for (const auto& number : numbers)
		std::cout << " " << number;
	std::cout << "\n";

	std::sort(numbers.begin(), numbers.end());
	
	int	index = binarySearch(numbers, target);
	std::cout << "find " << target << " -> ";
	if (index != -1)
		std::cout << "index ";
	std::cout << index << std::endl;
}
