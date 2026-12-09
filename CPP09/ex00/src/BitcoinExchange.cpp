/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:31:35 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/09 11:29:37 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(void)
{
	this->_loadDatabase("data.csv");
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	*this = other;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		this->_rates = other._rates;
	return (*this);
}

BitcoinExchange::~BitcoinExchange(void)
{
}

void	BitcoinExchange::_loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	while (std::getline(file, line))
	{
		if (line.empty() || line == "date,exchange_rate")
			continue;

		size_t	commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue;

		std::string	date = line.substr(0, commaPos);
		std::string	rateStr = line.substr(commaPos + 1);

		char	*endPtr = NULL;
		double	rate = std::strtod(rateStr.c_str(), &endPtr);

		if (endPtr != rateStr.c_str() && (*endPtr == '\0' || *endPtr == '\r'))
			this->_rates[date] = rate;
	}

	if (this->_rates.empty())
		throw std::runtime_error("Error: database is empty or invalid.");
}

////////////////////////// continuar //////////////////////////////////