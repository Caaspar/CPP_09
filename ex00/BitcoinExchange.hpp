/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 16:35:41 by caspar            #+#    #+#             */
/*   Updated: 2025/09/09 11:49:03 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <exception>
#include <algorithm>
#include <cctype>
#include <locale>
#include <iomanip>

#define APRIL 4
#define JUNE 6
#define SEPTEMBER 9
#define NOVEMBER 11

#define YEAR_MAX 2023
#define MONTHS_MAX 12
#define DAYS_MAX 31

class BitcoinExchange
{
    private:
        std::map<std::string, double>   _btc_data;
    public:
        BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& copy);
		BitcoinExchange&	operator=(const BitcoinExchange& op);
		~BitcoinExchange();

        std::map<std::string, double>   reading_data(const std::string &file);
        void                            reading_input(const std::string &file);
        
        bool                            isValidDate(const std::string &date);
        bool                            isValidValue(const std::string &value);

		void	calculate(std::string date, std::string value);

        class   notOpenData : public std::exception {
            const char* what() const throw() {
                return ("Error: could not open data file");
            }
        };

        class   notOpenArgv : public std::exception {
            const char* what() const throw() {
                return ("Error: could not open file");
            }
        };

        class   badInput : public std::exception {
            const char* what() const throw() {
                return ("Error: bad input");
            }
        };

        class   badDate : public std::exception {
            const char* what() const throw () {
                return ("Error: bad input => wrong date");
            }
        };

		class   notPositive : public std::exception {
            const char* what() const throw () {
                return ("Error: not a positive number.");
            }
        };

		class   tooLarge : public std::exception {
            const char* what() const throw () {
                return ("Error: too large a number.");
            }
        };
};

void    ltrim(std::string &s);
void    rtrim(std::string &s);
void    trim(std::string &s);