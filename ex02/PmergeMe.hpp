/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:02:51 by caspar            #+#    #+#             */
/*   Updated: 2025/09/11 10:43:26 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <vector>
#include <deque>
#include <limits.h>
#include <string>
#include <exception>
#include <algorithm>
#include <iomanip>
#include <ctime>

class PmergeMe
{
	private:
		std::vector<int>	_seqvector;
		std::deque<int>		_seqdeque;
	public:
		PmergeMe();
		PmergeMe(const PmergeMe& copy);
		PmergeMe&	operator=(const PmergeMe& op);
		~PmergeMe();

		void				setVector(const std::vector<int> &Numbers);
		void				setDeque(const std::deque<int> &Numbers);
		std::vector<int>	&getVector();
		std::deque<int>		&getDeque();

		bool				isInt(const std::string &str);
		bool				isPositive(const std::string &str);
		void				parsingArgs(int argc, char **argv, PmergeMe &Numbers);

		//algo
		template <typename T>
		void	createPairs(T &container, std::vector<std::pair<int, int> > &pairs, int &storage)
		{
			storage = -1;
			for (size_t i = 0; i + 1 < container.size(); i += 2)
				pairs.push_back(std::make_pair(container[i], container[i + 1]));
			if (container.size() % 2 != 0)
				storage = container[container.size() - 1];
		}

		void				sortPairs(std::vector<std::pair<int, int> > &pairs);
		void				insertionSortPairs(std::vector<std::pair<int, int> > &pairs);

		int					jacobsthal(int n);
		std::vector<int>	buildJacobsthalSequence(int size);

		template <typename T>
		void	createSeq(std::vector<std::pair<int, int> > &pairs, int storage, T &result)
		{
			T	Final;
			T	firstInPairs;

			if (pairs.empty())
			{
				if (storage != -1)
				{
					result.clear();
					result.push_back(storage);
				}
				return;
			}
			for (size_t i = 0; i < pairs.size(); i++)
			{
				firstInPairs.push_back(pairs[i].first);
				Final.push_back(pairs[i].second);
			}
			std::sort(Final.begin(), Final.end());
			Final.insert(Final.begin(), firstInPairs[0]);
			std::vector<int>	Seq = buildJacobsthalSequence(firstInPairs.size());
			for (size_t j = 0; j < Seq.size(); j++)
			{
				int idx = Seq[j];
				if (idx < (int)firstInPairs.size())
				{
					int item = firstInPairs[idx];
					typename T::iterator pos = std::lower_bound(Final.begin(), Final.end(), item);
					Final.insert(pos, item);
				}
			}
			for (size_t i = 1; i < firstInPairs.size(); i++)
			{
				if (std::find(Seq.begin(), Seq.end(), i) == Seq.end())
				{
					int item = firstInPairs[i];
					typename T::iterator pos = std::lower_bound(Final.begin(), Final.end(), item);
					Final.insert(pos, item);
				}
			}
			if (storage != -1)
			{
				typename T::iterator pos = std::lower_bound(Final.begin(), Final.end(), storage);
				Final.insert(pos, storage);
			}
			result = Final;
		}

		template <typename T>
		void	fordJohnsonSort(T &container)
		{
			if (container.size() <= 1) 
				return ;

			std::vector<std::pair<int,int> > pairs;
			int storage;

			createPairs(container, pairs, storage);
			sortPairs(pairs);
			insertionSortPairs(pairs);

			T result;
			createSeq(pairs, storage, result);
			container = result;
		}

		class   notInt : public std::exception {
            const char* what() const throw() {
                return ("Error: There are not only numbers");
            }
        };

		class   notPositive : public std::exception {
            const char* what() const throw() {
                return ("Error: There is a negative number");
            }
        };
};
