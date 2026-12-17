#include "PmergeMe.hpp"

/*
** Program entry point (ex02: PmergeMe)
** 1. Requires at least one positive integer argument (argc >= 2).
** 2. Instantiates PmergeMe and delegates validation, sorting, and timing.
** 3. Catches any runtime error (e.g., invalid input) and prints "Error" to stderr.
*/
int	main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		PmergeMe	sorter;
		sorter.run(argc, argv);
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return (1);
	}
	return (0);
}
