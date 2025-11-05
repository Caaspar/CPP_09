/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 16:35:55 by caspar            #+#    #+#             */
/*   Updated: 2025/09/09 11:48:44 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& copy)
{
	_btc_data = copy._btc_data;
}

BitcoinExchange&	BitcoinExchange::operator=(const BitcoinExchange& op)
{
	if (this != &op)
	{
		_btc_data = op._btc_data;
	}
	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

std::map<std::string, double>   BitcoinExchange::reading_data(const std::string &file)
{
	std::string						line;

    std::ifstream	file_data(file.c_str());
	if (!file_data.is_open())
		throw notOpenData();
	std::getline(file_data, line);
	while (std::getline(file_data, line))
	{
		size_t	point = line.find(',');
		if (point == std::string::npos)
			continue ;

		std::string	date = line.substr(0, point);
		std::string	price_str = line.substr(point + 1);

		double	price = std::strtod(price_str.c_str(), NULL);

		_btc_data[date] = price;
	}
	return (_btc_data);
}

bool	BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() == 10)
	{
		for (size_t i = 0; i < date.size(); i++)
		{
			if (i == 4 || i == 7)
				continue ;
			if (!isdigit(date[i]))
				throw badDate();
		}

		int	year = atoi(date.substr(0, 4).c_str());
		int	month = atoi(date.substr(5, 2).c_str());
		int	day = atoi (date.substr(8, 2).c_str());

		if (year < 2009 || year > YEAR_MAX || month < 1 || month > MONTHS_MAX)
			throw badDate();

		int	daysInMonths;
		if (month == APRIL || month == JUNE || month == SEPTEMBER || month == NOVEMBER)
			daysInMonths = 30;
		else
			daysInMonths = 31;
		if (day < 1 || day > daysInMonths)
			throw badDate();
	}
	else
		throw badDate();
	return (true);
}

bool	BitcoinExchange::isValidValue(const std::string &value)
{
	char	*end;
	double	number = std::strtod(value.c_str(), &end);

	if (*end != '\0')
		throw badInput();
	if (number < 0)
		throw notPositive();
	if (number > 1000)
		throw tooLarge();

	return (true);
}

void	ltrim(std::string &s)
{
	size_t	start = 0;
	while (start < s.size() && std::isspace(s[start]))
		start++;
	s.erase(0, start);
}

void	rtrim(std::string &s)
{
	if (s.empty())
		return;

	size_t	end = s.size() - 1;
	while (end > 0 && std::isspace(s[end]))
		end--;
	s.erase(end + 1);
}

void	trim(std::string &s)
{
	rtrim(s);
	ltrim(s);
}

void	BitcoinExchange::calculate(std::string date, std::string value)
{
	try {
		if (!isValidDate(date) || !isValidValue(value))
			return ;

		double	amount = std::strtod(value.c_str(), NULL);

		std::map<std::string, double>::iterator iterator = _btc_data.lower_bound(date);
		if (iterator == _btc_data.end() || iterator->first != date)
		{
			if (iterator == _btc_data.begin())
				throw badDate();
			--iterator;
		}
		double	price = iterator->second;
		std::cout << date << " => " << amount << " = " << std::fixed << std::setprecision(3) << amount * price << std::endl;
	}
	catch (std::exception &e)
	{
		std::cerr << e.what() << std::endl;
	}
}

void	BitcoinExchange::reading_input(const std::string &file)
{
	std::ifstream	input(file.c_str());
	if (!input.is_open())
		throw notOpenArgv();

	std::string	line;
	std::getline(input, line);
	while (getline(input, line))
	{
		if (line.empty())
			continue ;

		size_t	point = line.find('|');
		if (point == 0 || point == line.size() - 1 || point == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}

		std::string	date = line.substr(0, point);
		std::string	value = line.substr(point + 1);
		trim(date);
		trim(value);

		calculate(date, value);
	}
}
