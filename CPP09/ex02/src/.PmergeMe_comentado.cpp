#include "PmergeMe.hpp"

/* ========================================================================== */
/*                        ORTHODOX CANONICAL FORM                             */
/* ========================================================================== */

/* Default constructor: initializes empty _vec and _deq containers */
PmergeMe::PmergeMe(void)
{
}

/* Copy constructor: delegates attribute copying to the assignment operator */
PmergeMe::PmergeMe(const PmergeMe &other)
{
	*this = other;
}

/* Copy assignment operator: guards against self-assignment and copies both containers */
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vec = other._vec;
		this->_deq = other._deq;
	}
	return (*this);
}

/* Destructor: STL containers release their allocated memory automatically */
PmergeMe::~PmergeMe(void)
{
}

/* ========================================================================== */
/*                      STEP 1: INPUT AND TIMING HELPERS                      */
/* ========================================================================== */

/*
** Validates that a C-string represents a strictly positive 32-bit integer:
** 1. Rejects NULL or empty strings.
** 2. Ensures every character is an ASCII digit (blocks signs like '-', '+',
**    spaces, letters, or decimal points).
** 3. Converts via std::strtol (C++98 safe) with errno reset to detect overflow
**    beyond long, then enforces the range [1, INT_MAX].
*/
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

/*
** Computes the elapsed wall-clock time between two gettimeofday() snapshots
** in microseconds (1 second = 1,000,000 microseconds).
*/
double	PmergeMe::_elapsedMicroseconds(const struct timeval &start,
			const struct timeval &end)
{
	return ((static_cast<double>(end.tv_sec - start.tv_sec) * 1000000.0)
		+ static_cast<double>(end.tv_usec - start.tv_usec));
}

/* ========================================================================== */
/*                 STEP 2: FORD-JOHNSON FOR std::vector                       */
/* ========================================================================== */

/*
** Generates the optimal 0-based insertion order for pending elements pend[1..count-1]
** (pend[0], i.e., b_1, is inserted unconditionally before this order is used).
**
** Jacobsthal sequence: J(n) = J(n-1) + 2 * J(n-2) -> 1, 3, 5, 11, 21, 43, ...
** Within each block (lastInserted, hi], indices are emitted in reverse order:
**   - Block 1 (up to J=3):  index 2, then 1   (b_3, b_2)
**   - Block 2 (up to J=5):  index 4, then 3   (b_5, b_4)
**   - Block 3 (up to J=11): index 10 down to 5 (b_11 ... b_6)
**
** Why? Inserting backwards inside each Jacobsthal group guarantees that the
** binary search prefix in mainChain has size at most (2^k - 1), which is the
** exact sweet spot where binary search achieves minimal worst-case comparisons.
*/
std::vector<size_t>	PmergeMe::_jacobsthalOrderVec(size_t count)
{
	std::vector<size_t>	order;
	if (count <= 1)
		return (order);

	size_t	jPrev = 1;         /* J(1) */
	size_t	jCurr = 3;         /* J(2) */
	size_t	lastInserted = 1;  /* b_1 (index 0) is already in mainChain */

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

/*
** Sorts a std::vector<Elem> in-place using the Ford-Johnson (merge-insert) sort.
*/
void	PmergeMe::_fordJohnsonVec(std::vector<Elem> &arr)
{
	size_t	n = arr.size();

	/* Base case: 0 or 1 element is already sorted */
	if (n <= 1)
		return ;

	size_t	pairCount = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Elem	straggler;

	/* If n is odd, save the leftover element to be inserted via pend later */
	if (hasStraggler)
		straggler = arr[n - 1];

	/*
	** Phase 1: Pair elements 2-by-2 and compare each pair.
	** - origWinners[i] stores the larger element of pair i.
	** - losers[i]      stores the smaller element of pair i.
	** - winners[i]     holds (winner_value, i) so the recursive call sorts the
	**                  winners while preserving the original pair index i.
	*/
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

	/*
	** Phase 2: Recursively sort the winners using Ford-Johnson.
	** After this call, winners[0].first <= winners[1].first <= ... <= winners[pairCount-1].first,
	** and winners[i].second still points to the matching loser in losers[].
	*/
	_fordJohnsonVec(winners);

	/*
	** Phase 3: Build the initial mainChain and aligned pend list.
	** - Because b_1 <= a_1 and a_1 is the smallest winner, b_1 is guaranteed
	**   to be the global minimum among all paired elements. Placing b_1 at the
	**   front of mainChain requires 0 comparisons.
	** - mainChain starts as: [b_1, a_1, a_2, ..., a_m].
	** - pend stores:         [b_1, b_2, ..., b_m] (+ straggler if n is odd).
	** - posOfA[i] tracks the current index of a_{i+1} inside mainChain so we
	**   can upper-bound the binary search for b_{i+1} to elements before a_{i+1}.
	*/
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

	/*
	** Append the odd straggler to pend instead of inserting it separately at the
	** very end. This keeps the comparison count within the theoretical Ford-Johnson
	** worst-case bound F(n) (e.g., 7 for n=5, 66 for n=21).
	*/
	if (hasStraggler)
		pend.push_back(straggler);

	/*
	** Phase 4: Insert pend[1..] into mainChain using Jacobsthal order and
	** bounded binary search.
	** - For paired elements (idx < pairCount), search only [0, posOfA[idx])
	**   since pend[idx] <= its paired winner a.
	** - For the straggler (idx == pairCount), search the entire mainChain.
	*/
	std::vector<size_t>	order = _jacobsthalOrderVec(pend.size());

	for (size_t i = 0; i < order.size(); ++i)
	{
		size_t		idx = order[i];
		const Elem	&elem = pend[idx];
		size_t		left = 0;
		size_t		right = (idx < pairCount) ? posOfA[idx] : mainChain.size();

		/* Standard lower-bound binary search inside [left, right) */
		while (left < right)
		{
			size_t	mid = left + (right - left) / 2;
			if (elem.first < mainChain[mid].first)
				right = mid;
			else
				left = mid + 1;
		}

		/* Insert element at the found position */
		mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(left), elem);

		/* Every winner positioned at or after 'left' shifted one slot to the right */
		for (size_t k = 0; k < pairCount; ++k)
		{
			if (posOfA[k] >= left)
				++posOfA[k];
		}
	}

	/* Replace input vector with the fully sorted chain */
	arr = mainChain;
}

/* ========================================================================== */
/*                  STEP 3: FORD-JOHNSON FOR std::deque                       */
/* ========================================================================== */

/*
** Generates the exact same Jacobsthal insertion order as _jacobsthalOrderVec,
** implemented independently using std::deque<size_t>.
*/
std::deque<size_t>	PmergeMe::_jacobsthalOrderDeq(size_t count)
{
	std::deque<size_t>	order;
	if (count <= 1)
		return (order);

	size_t	jPrev = 1;         /* J(1) */
	size_t	jCurr = 3;         /* J(2) */
	size_t	lastInserted = 1;  /* b_1 (index 0) is already in mainChain */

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

/*
** Sorts a std::deque<Elem> in-place using the exact same Ford-Johnson algorithm
** steps as _fordJohnsonVec, keeping both containers completely decoupled.
*/
void	PmergeMe::_fordJohnsonDeq(std::deque<Elem> &arr)
{
	size_t	n = arr.size();

	/* Base case: 0 or 1 element is already sorted */
	if (n <= 1)
		return ;

	size_t	pairCount = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Elem	straggler;

	/* Save the unpaired element if n is odd */
	if (hasStraggler)
		straggler = arr[n - 1];

	/* Phase 1: Form pairs (larger, smaller) and tag each winner with pair index i */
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

	/* Phase 2: Recursively sort winners */
	_fordJohnsonDeq(winners);

	/* Phase 3: Build mainChain = [b_1, a_1, ..., a_m], pend, and winner positions */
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

	/* Include odd straggler in pend to preserve optimal comparison count */
	if (hasStraggler)
		pend.push_back(straggler);

	/* Phase 4: Insert pend[1..] in Jacobsthal order using bounded binary search */
	std::deque<size_t>	order = _jacobsthalOrderDeq(pend.size());

	for (size_t i = 0; i < order.size(); ++i)
	{
		size_t		idx = order[i];
		const Elem	&elem = pend[idx];
		size_t		left = 0;
		size_t		right = (idx < pairCount) ? posOfA[idx] : mainChain.size();

		/* Binary search within [left, right) */
		while (left < right)
		{
			size_t	mid = left + (right - left) / 2;
			if (elem.first < mainChain[mid].first)
				right = mid;
			else
				left = mid + 1;
		}

		/* Insert element and shift recorded positions of winners to the right */
		mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(left), elem);
		for (size_t k = 0; k < pairCount; ++k)
		{
			if (posOfA[k] >= left)
				++posOfA[k];
		}
	}

	/* Replace input deque with the sorted sequence */
	arr = mainChain;
}

/* ========================================================================== */
/*                   STEP 4: EXECUTION, TIMING AND OUTPUT                     */
/* ========================================================================== */

/*
** Coordinates the complete workflow:
** 1. Validates all command-line arguments upfront without touching containers.
** 2. Prints the unsorted sequence ("Before: ...").
** 3. Times loading + sorting on std::vector.
** 4. Times loading + sorting on std::deque.
** 5. Prints the sorted sequence ("After:  ...") and both elapsed times in us.
*/
void	PmergeMe::run(int argc, char **argv)
{
	int	val = 0;

	/* 1. Validate every argument before populating either container */
	for (int i = 1; i < argc; ++i)
	{
		if (!_isValidPositiveInt(argv[i], val))
			throw std::runtime_error("Error");
	}

	/* 2. Display original unsorted sequence */
	std::cout << "Before:";
	for (int i = 1; i < argc; ++i)
		std::cout << " " << std::strtol(argv[i], NULL, 10);
	std::cout << std::endl;

	struct timeval	start;
	struct timeval	end;

	/* 3. Measure data management (loading) + Ford-Johnson sort with std::vector */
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

	/* 4. Measure data management (loading) + Ford-Johnson sort with std::deque */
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

	/* 5. Display sorted sequence (from _vec) */
	std::cout << "After: ";
	for (size_t i = 0; i < this->_vec.size(); ++i)
		std::cout << " " << this->_vec[i];
	std::cout << std::endl;

	/* 6. Display timing comparison with fixed precision in microseconds */
	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << this->_vec.size()
		<< " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << this->_deq.size()
		<< " elements with std::deque  : " << deqTime << " us" << std::endl;
}
