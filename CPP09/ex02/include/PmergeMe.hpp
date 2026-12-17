/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 07:21:45 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/17 07:53:29 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <iomanip>
# include <string>
# include <vector>
# include <deque>
# include <utility>
# include <cstdlib>
# include <cctype>
# include <climits>
# include <cerrno>
# include <cstddef>
# include <stdexcept>
# include <sys/time.h>

class PmergeMe
{
	private:
		typedef std::pair<int, size_t>	Elem;

		std::vector<int>	_vec;
		std::deque<int>		_deq;

		static bool		_isValidPositiveInt(const char *str, int &value);
		static double	_elapsedMicroseconds(const struct timeval &start,
							const struct timeval &end);

		static std::vector<size_t>	_jacobsthalOrderVec(size_t count);
		static void					_fordJohnsonVec(std::vector<Elem> &arr);

		static std::deque<size_t>	_jacobsthalOrderDeq(size_t count);
		static void					_fordJohnsonDeq(std::deque<Elem> &arr);

	public:
		PmergeMe(void);
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe(void);

		void	run(int argc, char **argv);
};

#endif