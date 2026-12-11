/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:31:41 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/11 10:06:12 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>	// output
# include <fstream>		// to read the file
# include <sstream>
# include <string>
# include <map>
# include <cstdlib>		// strtod, atoi
#include <cctype>		// isdigit, isspace
#include <stdexcept>	// runtime_error

class BitcoinExchange
{
	private:
		
		std::map<std::string, double>	_rates;

		// reads csv and fill _rates
		void	_loadDatabase(const std::string &filename);
		// validates dates
		bool	_isValidDate(const std::string &date) const;
		// validate values
		bool	_isValidValue(const std::string &valStr, double &value) const;
		// understand and print a value
		void	_processLine(const std::string &line) const;

	public: // OCF
		BitcoinExchange(void);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange(void);

		// get input file, line by line
		void	processInputFile(const std::string &filename) const;
};

#endif