/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgross-s <cgross-s@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:16:07 by cgross-s          #+#    #+#             */
/*   Updated: 2026/12/16 07:51:30 by cgross-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/RPN.hpp"

RPN::RPN(void)
{
}

RPN::RPN(const RPN &other)
{
	*this = other;
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

RPN::~RPN(void)
{
}

bool	RPN::_isOperator(char c) const
{
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

void	RPN::_applyOperator(char op)
{
	if (this->_stack.size() < 2)
		throw std::runtime_error("Error");

	long	right = this->_stack.top();
	this->_stack.pop();
	long	left = this->_stack.top();
	this->_stack.pop();

	if (op == '+')
		this->_stack.push(left + right);
	else if (op == '-')
		this->_stack.push(left - right);
	else if (op == '*')
		this->_stack.push(left * right);
	else if (op == '/')
	{
		if (right == 0)
			throw std::runtime_error("Error");
		this->_stack.push(left / right);
	}
}

long	RPN::evaluate(const std::string &expression)
{
	std::istringstream	iss(expression);
	std::string			token;

	while (!this->_stack.empty())
		this->_stack.pop();

	while (iss >> token)
	{
		if (token.length() != 1)
			throw std::runtime_error("Error");

		char	c = token[0];
		if (std::isdigit(static_cast<unsigned char>(c)))
			this->_stack.push(c - '0');
		else if (this->_isOperator(c))
			this->_applyOperator(c);
		else
			throw std::runtime_error("Error");
	}

	if (this->_stack.size() != 1)
		throw std::runtime_error("Error");

	return (this->_stack.top());
}