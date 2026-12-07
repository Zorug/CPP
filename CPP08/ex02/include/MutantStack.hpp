/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 14:13:58 by cgross-s          #+#    #+#             */
/*   Updated: 2026/11/19 08:21:39 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ex02 - Mutated abomination
**
** std::stack is a "container adapter": underneath it stores data in
** another container (by default, std::deque) but only exposes push/pop/top/size/
** empty. It lacks begin()/end(), so it is not iterable.
**
** EXERCISE TRICK: the internal container is a PROTECTED member called
** 'c'. If we inherit from std::stack, we have access to 'c' and can expose its
** iterators. We end up with a normal stack + begin()/end().
*/

#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

/* <stack> provides std::stack (and, indirectly, the default container). */
#include <stack>

template <typename T>
class MutantStack : public std::stack<T> {
public:
    // 🏗️ Orthodox Canonical Form
    MutantStack() : std::stack<T>() {}
    MutantStack(const MutantStack &other) : std::stack<T>(other) {}
    MutantStack &operator=(const MutantStack &other) {
        if (this != &other) {
            std::stack<T>::operator=(other);
        }
        return *this;
    }
    virtual ~MutantStack() {}

    // 🔄 Iterator definitions
    typedef typename std::stack<T>::container_type::iterator iterator;
    typedef typename std::stack<T>::container_type::const_iterator const_iterator;

    // 🧭 Navigation methodsstack
    iterator begin() { return this->c.begin(); }
    iterator end() { return this->c.end(); }

    const_iterator begin() const { return this->c.begin(); }
    const_iterator end() const { return this->c.end(); }
};

#endif