/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:03:17 by caspar            #+#    #+#             */
/*   Updated: 2025/09/11 10:43:29 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe() : _seqvector(0), _seqdeque(0) {}

PmergeMe::PmergeMe(const PmergeMe& copy)
{
	_seqvector = copy._seqvector;
    _seqdeque = copy._seqdeque;
}

PmergeMe&	PmergeMe::operator=(const PmergeMe& op)
{
	if (this != &op)
	{
       _seqvector = op._seqvector;
       _seqdeque = op._seqdeque;
	}
	return (*this);
}

PmergeMe::~PmergeMe() {}

void    PmergeMe::setVector(const std::vector<int> &Numbers)
{
    _seqvector = Numbers;
}

void    PmergeMe::setDeque(const std::deque<int> &Numbers)
{
    _seqdeque = Numbers;
}

std::vector<int>    &PmergeMe::getVector()
{
    return (_seqvector);
}

std::deque<int>    &PmergeMe::getDeque()
{
    return (_seqdeque);
}

bool    PmergeMe::isInt(const std::string &str)
{
    if (str.empty())
        return (false);

    size_t	i = 0;
	if (i == str.size())
		return (false);
	while (i < str.size())
	{
		if (!std::isdigit(str[i]) || str[i] == '+' || str[i] == '-')
			return (false);
		i++;
	}
	return (true);
}

bool	PmergeMe::isPositive(const std::string &str)
{
	int	nb = std::atoi(str.c_str());
	if (nb < 0 || nb > INT_MAX)
		return (false);
	return (true);
}

void	PmergeMe::parsingArgs(int argc, char **argv, PmergeMe &Numbers)
{
	std::vector<int>	vec;
	std::deque<int>		deq;

	for (int i = 1; i < argc; ++i)
	{
		std::string	str = argv[i];

		if (!isInt(str))
			throw notInt();
		if (!isPositive(str))
			throw notPositive();

		int	nb = std::atoi(str.c_str());
		vec.push_back(nb);
		deq.push_back(nb);
	}
	Numbers.setVector(vec);
	Numbers.setDeque(deq);
}

// ------------------
// 	  Ford-johnson
// ------------------

void	PmergeMe::sortPairs(std::vector<std::pair<int, int> > &pairs)
{
	for (size_t i = 0; i < pairs.size(); i++)
	{
		if (pairs[i].first > pairs[i].second)
		{
			int tmp = pairs[i].first;
			pairs[i].first = pairs[i].second;
			pairs[i].second = tmp;
		}
	}
}

void	PmergeMe::insertionSortPairs(std::vector<std::pair<int, int> > &pairs)
{
	for (size_t i = 1; i < pairs.size(); i++)
	{
		std::pair<int, int>	tmp = pairs[i];
		int					j = i - 1;
		while (j >= 0 && pairs[j].second > tmp.second)
		{
			pairs[j + 1] = pairs[j];
			j--;
		}
		pairs[j + 1] = tmp;
	}
}

int	PmergeMe::jacobsthal(int n)
{
	if (n == 0)
		return (0);
	if (n == 1)
		return (1);
	int	a = 0, b = 1, result = 0;
	for (int i = 2; i <= n; i++)
	{
		result = b + 2 * a;
		a = b;
		b = result;
	}
	return (result);
}

std::vector<int>	PmergeMe::buildJacobsthalSequence(int size)
{
	std::vector<int>	Sequence;
	int					n = 3;
	while (jacobsthal(n) < size - 1)
	{
		Sequence.push_back(jacobsthal(n));
		n++;
	}
	return (Sequence);
}
