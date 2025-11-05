/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 16:37:44 by cgerner           #+#    #+#             */
/*   Updated: 2025/09/08 14:50:50 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN& copy)
{
	_list = copy._list;
}

RPN&	RPN::operator=(const RPN& op)
{
	if (this != &op)
	{
        _list = op._list;
	}
	return (*this);
}

RPN::~RPN() {}

bool	RPN::isOperator(const std::string &av)
{
	if (av == "+" || av == "-" || av == "/" || av == "*")
		return (true);
	else
		return (false);
}

void	RPN::calculate(std::string token)
{
	int	b = _list.back(); _list.pop_back();
	int	a = _list.back(); _list.pop_back();
	int	result;

	if (token == "+")
		result = a + b;
	else if (token == "-")
		result = a - b;
	else if (token == "*")
		result = a * b;
	else if (token == "/")
	{
		if (b == 0)
			throw divisionZero();
		result = a / b;
	}
	_list.push_back(result);
}

void	RPN::tokenization(const std::string &av)
{
	std::istringstream	splitchar(av); //split la string char par char
	std::string			token; //représente un char

	while (splitchar >> token)
	{
		if (token.size() == 1 && std::isdigit(token[0]))
		{
			int	value = token[0] - '0';
			_list.push_back(value);
		}
		else if (isOperator(token))
		{
			if (_list.size() < 2)
				throw notEnough();
			calculate(token);
		}
		else
			throw invalidToken();
	}
	if (_list.size() != 1)
		throw oneLastValue();
	else
		std::cout << _list.back() << std::endl;
}