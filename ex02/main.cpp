/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:03:03 by caspar            #+#    #+#             */
/*   Updated: 2025/09/08 13:43:40 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
       	std::cerr << "Error: there must be at least two arguments." << std::endl;
		return (1);
    }
	try {
		PmergeMe numbers;

		numbers.parsingArgs(argc, argv, numbers);
		std::cout	<< "Before: ";
		for (size_t i = 0; i < numbers.getVector().size(); i++)
			std::cout << numbers.getVector()[i] << " ";
		std::cout	<< std::endl;

		clock_t	vec = clock();
		numbers.fordJohnsonSort(numbers.getVector());
		clock_t	endVec = clock();

		clock_t	deq = clock();
		numbers.fordJohnsonSort(numbers.getDeque());
		clock_t	endDeq = clock();

		std::cout	<< "After: ";
		for (size_t j = 0; j < numbers.getVector().size(); j++)
			std::cout << numbers.getVector()[j] << " ";
		std::cout	<< std::endl;

		double timeVec = (double)(endVec - vec) * 1000000.0 / CLOCKS_PER_SEC;
		double timeDeq = (double)(endDeq - deq) * 1000000.0 / CLOCKS_PER_SEC;
		std::cout	<< "Time to process a range of " << numbers.getVector().size()
					<< " elements with std::vector : " << std::fixed << std::setprecision(5)
					<< timeVec << " us" << std::endl;
		std::cout	<< "Time to process a range of " << numbers.getDeque().size()
					<< " elements with std::deque : " << std::fixed << std::setprecision(5)
					<< timeDeq << " us" << std::endl;
	}
	catch (std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return (1);
	}
	return (0);
}
