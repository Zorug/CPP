/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:31:41 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/10 07:51:53 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <map>
# include <cstdlib>
#include <cctype>
#include <stdexcept>

class BitcoinExchange
{
	private:
		std::map<std::string, double>	_rates;

		void	_loadDatabase(const std::string &filename);
		bool	_isValidDate(const std::string &date) const;
		bool	_isValidValue(const std::string &valStr, double &value) const;
		void	_processLine(const std::string &line) const;

	public:
		BitcoinExchange(void);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange(void);

		void	processInputFile(const std::string &filename) const;
};

#endif