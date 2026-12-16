/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:16:22 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/14 10:16:23 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <sstream>
# include <string>
# include <stack>
# include <list>
# include <cctype>
# include <stdexcept>

class RPN
{
	private:
		std::stack<long, std::list<long> >	_stack;

		bool	_isOperator(char c) const;
		void	_applyOperator(char op);

	public:
		RPN(void);
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN(void);

		long	evaluate(const std::string &expression);
};

#endif