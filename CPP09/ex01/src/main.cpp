/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:16:17 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/19 16:41:21 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/RPN.hpp"

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		RPN		calculator;
		long	result = calculator.evaluate(argv[1]);

		std::cout << result << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return (1);
	}
	return (0);
}

/*
make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"   # Expected: 42
./RPN "7 7 * 7 -"                   # Expected: 42
./RPN "1 2 * 2 / 2 * 2 4 - +"       # Expected: 0
./RPN "(1 + 1)"                     # Expected: Error (on stderr)
./RPN "5 0 /"                       # Expected: Error (division by zero)
./RPN "10 2 +"                      # Expected: Error (number >= 10)
./RPN "1 2 3 +"                     # Expected: Error (leftover number on stack)
./RPN ""                            # Expected: Error (empty string)
*/