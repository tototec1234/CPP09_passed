/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 19:13:26 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/BitcoinExchange.hpp"
#include <cctype>

/* ************************************************************************** */
// Orthodox Canonical Form
/* ************************************************************************** */

BitcoinExchange::BitcoinExchange(){}

BitcoinExchange::~BitcoinExchange(){}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& src){
   this->_coinsData = src._coinsData;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& rhs){
	this->_coinsData = rhs._coinsData;
	return (*this);    
}

/* ************************************************************************** */
void BitcoinExchange::loadDataCsv(const std::string& filename){
	std::ifstream   db(filename.c_str());
	std::string     line;

	if(!db.is_open())	{
		std::cout << "Error : couldn't open csv file." << std::endl;
		return;
	}

	std::getline(db, line);

	if(line != "date,exchange_rate")	{
		std::cout << "Error : couldn't read csv file." << std::endl;
		return;
	}
	while(std::getline(db, line))	{
		size_t comma_position = line.find(',');
		if (comma_position == std::string::npos)
			continue;
		std::string date_string = line.substr(0, comma_position);
		std::string price_string = line.substr(comma_position + 1);
		double exchange_rate = std::strtod(price_string.c_str(), NULL);
		this->_coinsData[date_string] = exchange_rate;
	}
}

/* ************************************************************************** */
void BitcoinExchange::processInputFile(const char* path){
	std::ifstream file(path);
	std::string line;

	if (!file.is_open())	{
		std::cout << "Error: could not open file." << std::endl;
		return;
	}
	if (this->_coinsData.empty())	{
		std::cout << "Error: csv file is empty." << std::endl;
		return;
	}
	
	while (std::getline(file, line))	{
		if (line == "date | value")
			continue;
		if (line.empty())
			continue;
		size_t pos = line.find('|');
		if (pos == std::string::npos || pos == 0 || pos + 1 >= line.length())		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		// | の前後にスペースがあることを確認（形式: "date | value"）
		if (pos == 0 || line[pos - 1] != ' ' || pos + 1 >= line.length() || line[pos + 1] != ' ')		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string date = line.substr(0, pos - 1);
		std::string value_str = line.substr(pos + 2);
		
		if (!isValidDate(date))		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		if (!isValidValue(value_str))			continue;
		double val = std::strtod(value_str.c_str(), NULL);
		lookupAndPrint(date, val);
	}
}

/* ************************************************************************** */
bool BitcoinExchange::isValidDate(const std::string& date) const {
	int Y, M, D;
	struct tm parsed_date;

	std::memset(&parsed_date, 0, sizeof(struct tm));
	if (date.length() != 10)
		return (false);
	for (int i = 0; i < 10; i++)	{
		if (i == 4 || i == 7) {
			if (date[i] != '-')
				return (false);
		} else {
			if (!std::isdigit(static_cast<unsigned char>(date[i])))
				return (false);
		}
	}
	Y = std::atoi(date.substr(0, 4).c_str());
	M = std::atoi(date.substr(5, 2).c_str());
	D = std::atoi(date.substr(8, 2).c_str());
	parsed_date.tm_year = Y - 1900;
	parsed_date.tm_mon = M - 1;
	parsed_date.tm_mday = D;
	time_t cal = std::mktime(&parsed_date);
	if (cal == (time_t)-1)
		return (false);
	if (parsed_date.tm_year != Y - 1900 || parsed_date.tm_mon != M - 1 || parsed_date.tm_mday != D)
		return (false);
	return (true);
}

/* ************************************************************************** */
bool BitcoinExchange::isValidValue(const std::string& value) const {
	char* end;
	double dValue = std::strtod(value.c_str(), &end);

	if (*end != '\0' || end == value.c_str())	{
		std::cout << "Error: bad input => " << value << std::endl;
		return (false);
	}
	if (dValue < 0.0)	{
		std::cout << "Error: not a positive number." << std::endl;
		return (false);
	}
	if (dValue > 1000.0)	{
		std::cout << "Error: too large a number." << std::endl;
		return (false);
	}
	return (true);
}

/* ************************************************************************** */
void BitcoinExchange::lookupAndPrint(const std::string& date, double value) const {
	std::map<std::string, double>::const_iterator exact_match = this->_coinsData.find(date);
	
	if (exact_match != this->_coinsData.end())	{
		std::cout << date << " => " << value << " = " << (value * exact_match->second) << std::endl;
		return;
	}

	std::map<std::string, double>::const_iterator it = this->_coinsData.lower_bound(date);
	if (it == this->_coinsData.begin())	{
		std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
	} else {
		--it;
		std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
	}
}



/* ************************************************************************** */
