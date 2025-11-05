/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 16:37:56 by cgerner           #+#    #+#             */
/*   Updated: 2025/09/08 14:22:28 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <list>
#include <sstream>
#include <cctype>

class RPN
{
    private:
        std::list<int>  _list;
    public:
    	RPN();
		RPN(const RPN& copy);
		RPN&	operator=(const RPN& op);
		~RPN();

		bool		isOperator(const std::string &av);
		void		calculate(std::string token);
        void		tokenization(const std::string &av);

		class   notEnough : public std::exception {
            const char* what() const throw() {
                return ("Error: There must be more number.");
            }
        };

		class   divisionZero : public std::exception {
            const char* what() const throw() {
                return ("Error: You can't divide by zero here.");
            }
        };

		class   invalidToken : public std::exception {
            const char* what() const throw() {
                return ("Error: There is an invalid token.");
            }
        };

		class   oneLastValue : public std::exception {
            const char* what() const throw() {
                return ("Error: There must only be one value left.");
            }
        };
};
