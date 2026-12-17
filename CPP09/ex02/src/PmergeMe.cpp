/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 07:22:06 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/17 08:38:32 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/PmergeMe.hpp"

/* ========================================================================== */
/*                        ORTHODOX CANONICAL FORM                             */
/* ========================================================================== */

PmergeMe::PmergeMe(void)
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	*this = other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vec = other._vec;
		this->_deq = other._deq;
	}
	return (*this);
}

PmergeMe::~PmergeMe(void)
{
}

/* ========================================================================== */
/*                            HELPER FUNCTIONS                                */
/* ========================================================================== */

bool	PmergeMe::_isValidPositiveInt(const char *str, int &value)
{
	if (!str || str[0] == '\0')
		return (false);
	for (size_t i = 0; str[i] != '\0'; ++i)
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			return (false);
	}
	errno = 0;
	char	*endPtr = NULL;
	long	num = std::strtol(str, &endPtr, 10);
	if (errno == ERANGE || *endPtr != '\0' || num <= 0 || num > INT_MAX)
		return (false);
	value = static_cast<int>(num);
	return (true);
}

double	PmergeMe::_elapsedMicroseconds(const struct timeval &start,
			const struct timeval &end)
{
	return ((static_cast<double>(end.tv_sec - start.tv_sec) * 1000000.0)
		+ static_cast<double>(end.tv_usec - start.tv_usec));
}

/* ========================================================================== */
/*                   FORD-JOHNSON FOR std::vector                             */
/* ========================================================================== */

std::vector<size_t>	PmergeMe::_jacobsthalOrderVec(size_t count)
{
	std::vector<size_t>	order;
	if (count <= 1)
		return (order);

	size_t	jPrev = 1;
	size_t	jCurr = 3;
	size_t	lastInserted = 1;

	while (lastInserted < count)
	{
		size_t	hi = (jCurr < count) ? jCurr : count;
		for (size_t idx = hi - 1; idx >= lastInserted; --idx)
			order.push_back(idx);
		lastInserted = hi;
		size_t	jNext = jCurr + 2 * jPrev;
		jPrev = jCurr;
		jCurr = jNext;
	}
	return (order);
}

void	PmergeMe::_fordJohnsonVec(std::vector<Elem> &arr)
{
	size_t	n = arr.size();
	if (n <= 1)
		return ;

	size_t	pairCount = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Elem	straggler;

	if (hasStraggler)
		straggler = arr[n - 1];

	/* 1. Group into pairs (larger, smaller), keeping the link via index i */
	std::vector<Elem>	origWinners;
	std::vector<Elem>	losers;
	std::vector<Elem>	winners;

	for (size_t i = 0; i < pairCount; ++i)
	{
		const Elem	&first = arr[2 * i];
		const Elem	&second = arr[2 * i + 1];

		if (first.first >= second.first)
		{
			origWinners.push_back(first);
			losers.push_back(second);
		}
		else
		{
			origWinners.push_back(second);
			losers.push_back(first);
		}
		winners.push_back(std::make_pair(origWinners[i].first, i));
	}

	/* 2. Recursively sort the larger elements */
	_fordJohnsonVec(winners);

	/* 3. Build mainChain with b0 at the front (0 comparisons) and collect pend */
	std::vector<Elem>	mainChain;
	std::vector<Elem>	pend;
	std::vector<size_t>	posOfA;

	for (size_t i = 0; i < pairCount; ++i)
	{
		size_t	origIdx = winners[i].second;
		if (i == 0)
			mainChain.push_back(losers[origIdx]);
		posOfA.push_back(mainChain.size());
		mainChain.push_back(origWinners[origIdx]);
		pend.push_back(losers[origIdx]);
	}
	if (hasStraggler)
		pend.push_back(straggler);

	/* 4. Insert the remaining elements (including the straggler) in Jacobsthal order */
	std::vector<size_t>	order = _jacobsthalOrderVec(pend.size());

	for (size_t i = 0; i < order.size(); ++i)
	{
		size_t		idx = order[i];
		const Elem	&elem = pend[idx];
		size_t		left = 0;
		size_t		right = (idx < pairCount) ? posOfA[idx] : mainChain.size();

		while (left < right)
		{
			size_t	mid = left + (right - left) / 2;
			if (elem.first < mainChain[mid].first)
				right = mid;
			else
				left = mid + 1;
		}
		mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(left), elem);
		for (size_t k = 0; k < pairCount; ++k)
		{
			if (posOfA[k] >= left)
				++posOfA[k];
		}
	}
	arr = mainChain;
}

/* ========================================================================== */
/*                    FORD-JOHNSON FOR std::deque                             */
/* ========================================================================== */

std::deque<size_t>	PmergeMe::_jacobsthalOrderDeq(size_t count)
{
	std::deque<size_t>	order;
	if (count <= 1)
		return (order);

	size_t	jPrev = 1;
	size_t	jCurr = 3;
	size_t	lastInserted = 1;

	while (lastInserted < count)
	{
		size_t	hi = (jCurr < count) ? jCurr : count;
		for (size_t idx = hi - 1; idx >= lastInserted; --idx)
			order.push_back(idx);
		lastInserted = hi;
		size_t	jNext = jCurr + 2 * jPrev;
		jPrev = jCurr;
		jCurr = jNext;
	}
	return (order);
}

void	PmergeMe::_fordJohnsonDeq(std::deque<Elem> &arr)
{
	size_t	n = arr.size();
	if (n <= 1)
		return ;

	size_t	pairCount = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Elem	straggler;

	if (hasStraggler)
		straggler = arr[n - 1];

	/* 1. Group into pairs (larger, smaller), keeping the link via index i */
	std::deque<Elem>	origWinners;
	std::deque<Elem>	losers;
	std::deque<Elem>	winners;

	for (size_t i = 0; i < pairCount; ++i)
	{
		const Elem	&first = arr[2 * i];
		const Elem	&second = arr[2 * i + 1];

		if (first.first >= second.first)
		{
			origWinners.push_back(first);
			losers.push_back(second);
		}
		else
		{
			origWinners.push_back(second);
			losers.push_back(first);
		}
		winners.push_back(std::make_pair(origWinners[i].first, i));
	}

	/* 2. Recursively sort the larger elements */
	_fordJohnsonDeq(winners);

	/* 3. Build mainChain with b0 at the front (0 comparisons) and collect pend */
	std::deque<Elem>	mainChain;
	std::deque<Elem>	pend;
	std::deque<size_t>	posOfA;

	for (size_t i = 0; i < pairCount; ++i)
	{
		size_t	origIdx = winners[i].second;
		if (i == 0)
			mainChain.push_back(losers[origIdx]);
		posOfA.push_back(mainChain.size());
		mainChain.push_back(origWinners[origIdx]);
		pend.push_back(losers[origIdx]);
	}
	if (hasStraggler)
		pend.push_back(straggler);

	/* 4. Insert the remaining elements (including the straggler) in Jacobsthal order */
	std::deque<size_t>	order = _jacobsthalOrderDeq(pend.size());

	for (size_t i = 0; i < order.size(); ++i)
	{
		size_t		idx = order[i];
		const Elem	&elem = pend[idx];
		size_t		left = 0;
		size_t		right = (idx < pairCount) ? posOfA[idx] : mainChain.size();

		while (left < right)
		{
			size_t	mid = left + (right - left) / 2;
			if (elem.first < mainChain[mid].first)
				right = mid;
			else
				left = mid + 1;
		}
		mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(left), elem);
		for (size_t k = 0; k < pairCount; ++k)
		{
			if (posOfA[k] >= left)
				++posOfA[k];
		}
	}
	arr = mainChain;
}

/* ========================================================================== */
/*                         EXECUTION AND TIMING                               */
/* ========================================================================== */

void	PmergeMe::run(int argc, char **argv)
{
	int	val = 0;

	/* Validate all arguments upfront without populating any container */
	for (int i = 1; i < argc; ++i)
	{
		if (!_isValidPositiveInt(argv[i], val))
			throw std::runtime_error("Error");
	}

	std::cout << "Before:";
	for (int i = 1; i < argc; ++i)
		std::cout << " " << std::strtol(argv[i], NULL, 10);
	std::cout << std::endl;

	struct timeval	start;
	struct timeval	end;

	/* Timing and sorting with std::vector */
	gettimeofday(&start, NULL);
	this->_vec.clear();
	std::vector<Elem>	vecItems;
	for (int i = 1; i < argc; ++i)
	{
		int	num = static_cast<int>(std::strtol(argv[i], NULL, 10));
		this->_vec.push_back(num);
		vecItems.push_back(std::make_pair(num, static_cast<size_t>(i - 1)));
	}
	_fordJohnsonVec(vecItems);
	for (size_t i = 0; i < vecItems.size(); ++i)
		this->_vec[i] = vecItems[i].first;
	gettimeofday(&end, NULL);
	double	vecTime = _elapsedMicroseconds(start, end);

	/* Timing and sorting with std::deque */
	gettimeofday(&start, NULL);
	this->_deq.clear();
	std::deque<Elem>	deqItems;
	for (int i = 1; i < argc; ++i)
	{
		int	num = static_cast<int>(std::strtol(argv[i], NULL, 10));
		this->_deq.push_back(num);
		deqItems.push_back(std::make_pair(num, static_cast<size_t>(i - 1)));
	}
	_fordJohnsonDeq(deqItems);
	for (size_t i = 0; i < deqItems.size(); ++i)
		this->_deq[i] = deqItems[i].first;
	gettimeofday(&end, NULL);
	double	deqTime = _elapsedMicroseconds(start, end);

	std::cout << "After: ";
	for (size_t i = 0; i < this->_vec.size(); ++i)
		std::cout << " " << this->_vec[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << this->_vec.size()
		<< " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << this->_deq.size()
		<< " elements with std::deque  : " << deqTime << " us" << std::endl;
}