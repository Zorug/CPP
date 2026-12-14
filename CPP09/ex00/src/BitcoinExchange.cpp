/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:31:35 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/11 10:32:15 by cgross-s         ###   ########.fr       */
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

/* ========================================================================== */
/*                     STEP 1: LOAD THE DATABASE                              */
/* ========================================================================== */

void	BitcoinExchange::_loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	while (std::getline(file, line))
	{
		// ignore header and empty lines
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

/* ========================================================================== */
/*                 STEP 2: READ AND PROCESS INPUT FILE                        */
/* ========================================================================== */

void	BitcoinExchange::processInputFile(const std::string &filename) const
{
	std::ifstream	file(filename.c_str());
	std::string		line;
	bool			firstLine = true;

	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return ;
	}
	while (std::getline(file, line))
	{
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);
		if (line.empty())
			continue ;
		if (firstLine && line == "date | value")
		{
			firstLine = false;
			continue ;
		}
		firstLine = false;
		this->_processLine(line);
	}
}

/* ========================================================================== */
/*                   STEP 3: VALIDATION OF DATE AND VALUE                     */
/* ========================================================================== */

bool	BitcoinExchange::_isValidDate(const std::string &date) const
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.length(); ++i)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return (false);

	int	daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		daysInMonth[1] = 29;

	return (day <= daysInMonth[month - 1]);
}

bool	BitcoinExchange::_isValidValue(const std::string &valStr, double &value) const
{
	if (valStr.empty() || std::isspace(static_cast<unsigned char>(valStr[0])))
		return (false);

	bool	hasDot = false;
	bool	hasDigit = false;
	for (size_t i = 0; i < valStr.length(); ++i)
	{
		if (i == 0 && (valStr[i] == '+' || valStr[i] == '-'))
			continue ;
		if (valStr[i] == '.')
		{
			if (hasDot)
				return (false);
			hasDot = true;
		}
		else if (std::isdigit(static_cast<unsigned char>(valStr[i])))
			hasDigit = true;
		else
			return (false);
	}
	if (!hasDigit)
		return (false);

	char	*endPtr = NULL;
	value = std::strtod(valStr.c_str(), &endPtr);
	return (*endPtr == '\0');
}

/* ========================================================================== */
/*          STEP 4: RESEARCH IN THE TREE (UPPER_BOUND) AND CALCULATION        */
/* ========================================================================== */

void	BitcoinExchange::_processLine(const std::string &line) const
{
	size_t	pipePos = line.find(" | ");
	if (pipePos == std::string::npos)
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	std::string	date = line.substr(0, pipePos);
	std::string	valStr = line.substr(pipePos + 3);
	double		value = 0.0;

	if (!this->_isValidDate(date) || !this->_isValidValue(valStr, value))
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}
	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}
	if (value > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return ;
	}


	
	std::map<std::string, double>::const_iterator	it = this->_rates.upper_bound(date);
	if (it == this->_rates.begin())
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}
	--it;
	std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
}
