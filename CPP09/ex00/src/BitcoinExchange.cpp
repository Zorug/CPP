/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:31:35 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/19 15:48:43 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/BitcoinExchange.hpp"

/* ========================================================================== */
/*                        ORTHODOX CANONICAL FORM                             */
/* ========================================================================== */

/*
** Default constructor:
** As soon as a BitcoinExchange object is instantiated, it automatically loads
** the historical database "data.csv" into memory (_rates).
*/
BitcoinExchange::BitcoinExchange(void)
{
	this->_loadDatabase("data.csv");
}

/* Copy constructor: delegates attribute copying to the assignment operator */
BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	*this = other;
}

/* Copy assignment operator: guards against self-assignment and copies the internal std::map */
BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		this->_rates = other._rates;
	return (*this);
}

/* Destructor: std::map automatically frees its internal tree when going out of scope */
BitcoinExchange::~BitcoinExchange(void)
{
}

/* ========================================================================== */
/*                      STEP 1: LOAD THE DATABASE                             */
/* ========================================================================== */

/*
** Reads the CSV file ("date,exchange_rate") line by line and inserts each pair
** into the red-black tree of std::map (_rates).
*/
void	BitcoinExchange::_loadDatabase(const std::string &filename)
{
	/* In C++98, std::ifstream requires const char* (so we use .c_str()) */
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	while (std::getline(file, line))
	{
		/* Ignores empty lines and the initial CSV header */
		if (line.empty() || line == "date,exchange_rate")
			continue ;

		/* Finds the comma separating the date from the exchange rate */
		size_t	commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue ;

		std::string	date = line.substr(0, commaPos);
		std::string	rateStr = line.substr(commaPos + 1);

		/* Converts the rate to double using std::strtod (C++98 compatible) */
		char	*endPtr = NULL;
		double	rate = std::strtod(rateStr.c_str(), &endPtr);

		/* Ensures the conversion succeeded and there is no trailing garbage on the line */
		if (endPtr != rateStr.c_str() && (*endPtr == '\0' || *endPtr == '\r'))
			this->_rates[date] = rate;
	}

	/* If no valid entry was loaded, aborts execution */
	if (this->_rates.empty())
		throw std::runtime_error("Error: database is empty or invalid.");
}

/* ========================================================================== */
/*                 STEP 2: READ AND PROCESS THE INPUT FILE                    */
/* ========================================================================== */

/*
** Opens the file passed by the user (argv[1]), skips the "date | value"
** header on the first line (if present), and forwards each line for
** validation and calculation.
*/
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
		/* Removes trailing '\r' (carriage return) in case the file uses CRLF format */
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (line.empty())
			continue ;

		/* Skips the header only if it appears on the first non-empty line */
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
/*                   STEP 3: DATE AND VALUE VALIDATION                        */
/* ========================================================================== */

/*
** Checks whether the date strictly matches the "YYYY-MM-DD" format and
** corresponds to a real calendar day (including leap years).
*/
bool	BitcoinExchange::_isValidDate(const std::string &date) const
{
	/* Exact length of 10 characters with hyphens at positions 4 and 7 */
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (false);

	/* All remaining characters must be numeric digits */
	for (size_t i = 0; i < date.length(); ++i)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	/* Extracts year, month, and day */
	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return (false);

	/* Days-per-month table; adjusts February to 29 in leap years */
	int	daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		daysInMonth[1] = 29;

	return (day <= daysInMonth[month - 1]);
}

/*
** Validates the number syntax before converting it to double:
** - Blocks leading spaces, multiple decimal points, or invalid characters
**   (such as "nan", "inf", or "12a") that std::strtod would accept on its own.
** - Uses double to avoid overflow on values above INT_MAX (e.g., 2147483648).
*/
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
/*             STEP 4: TREE LOOKUP (UPPER_BOUND) AND CALCULATION              */
/* ========================================================================== */

/*
** Parses a line in the "YYYY-MM-DD | value" format, applies all validation
** rules in the order expected by the subject, and queries the std::map.
*/
void	BitcoinExchange::_processLine(const std::string &line) const
{
	/* 1. Checks for the exact separator " | " */
	size_t	pipePos = line.find(" | ");
	if (pipePos == std::string::npos)
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	std::string	date = line.substr(0, pipePos);
	std::string	valStr = line.substr(pipePos + 3);
	double		value = 0.0;

	/* 2. Validates the date format and the numeric syntax of the value */
	if (!this->_isValidDate(date) || !this->_isValidValue(valStr, value))
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	/* 3. Validates the range allowed by the subject: [0, 1000] */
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

	/*
	** 4. Lookup in the std::map tree:
	** upper_bound(date) returns the first node with a key strictly > date.
	** - If it == _rates.begin(), the requested date is earlier than the first
	**   record in the database (2009-01-02), so no prior rate exists.
	** - Otherwise, step back one position (--it) to obtain either the exact
	**   requested date (if it exists) or the closest preceding date.
	*/
	std::map<std::string, double>::const_iterator	it = this->_rates.upper_bound(date);
	if (it == this->_rates.begin())
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}
	--it;

	/* 5. Multiplies the quantity by the found rate (it->second) and prints it */
	std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
}