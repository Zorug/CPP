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

/*
** Class PmergeMe (C++98 - Orthodox Canonical Form)
**
** Responsible for:
** 1. Validating a sequence of strictly positive integers passed via argv
**    (values in [1, INT_MAX]; rejects zero, negatives, non-digits, overflow).
** 2. Sorting the sequence using the Ford-Johnson algorithm (merge-insert sort),
**    which minimizes the worst-case number of element comparisons.
** 3. Running the exact same algorithm independently on two distinct STL
**    sequence containers — std::vector and std::deque — to satisfy Module 09's
**    no-container-reuse rule (std::map used in ex00, std::stack/list in ex01)
**    and measuring the elapsed execution time of each in microseconds.
*/
class PmergeMe
{
	private:
		/*
		** Internal tagged element: (value, tracking_index).
		** Storing an index alongside each integer preserves the exact link
		** between every winner (larger element) and its paired loser (smaller
		** element) across recursive calls, even when the input has duplicates.
		*/
		typedef std::pair<int, size_t>	Elem;

		/*
		** Two independent sequence containers required by the subject:
		** - std::vector<int>: contiguous dynamic array (excellent CPU cache
		**   locality, fast random access, shifting cost on middle inserts).
		** - std::deque<int>:  segmented blocks indexed by a pointer map (O(1)
		**   random access with slight indirection overhead).
		*/
		std::vector<int>	_vec;
		std::deque<int>		_deq;

		/* Input validation and timing helpers (container-independent) */
		static bool		_isValidPositiveInt(const char *str, int &value);
		static double	_elapsedMicroseconds(const struct timeval &start,
							const struct timeval &end);

		/* Ford-Johnson implementation strictly using std::vector */
		static std::vector<size_t>	_jacobsthalOrderVec(size_t count);
		static void					_fordJohnsonVec(std::vector<Elem> &arr);

		/* Ford-Johnson implementation strictly using std::deque */
		static std::deque<size_t>	_jacobsthalOrderDeq(size_t count);
		static void					_fordJohnsonDeq(std::deque<Elem> &arr);

	public:
		/* Orthodox Canonical Form (required in C++ Modules 02 through 09) */
		PmergeMe(void);
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe(void);

		/* Public entry point: validates input, sorts both containers, prints results */
		void	run(int argc, char **argv);
};

#endif
