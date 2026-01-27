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
// #include <iomanip>  // 15桁精度表示用（レビュー時にコメントアウトを外す）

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
		// 15桁精度表示用（レビュー時にコメントアウトを外す）
		// std::ios_base::fmtflags old_flags = std::cout.flags();
		// std::streamsize old_precision = std::cout.precision();
		// std::cout << std::fixed << std::setprecision(15);
		// std::cout << date << " => " << value << " = " << (value * exact_match->second) << std::endl;
		// std::cout.flags(old_flags);
		// std::cout.precision(old_precision);
		return;
	}

	std::map<std::string, double>::const_iterator it = this->_coinsData.lower_bound(date);
	if (it == this->_coinsData.begin())	{
		std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
		// 15桁精度表示用（レビュー時にコメントアウトを外す）
		// std::ios_base::fmtflags old_flags = std::cout.flags();
		// std::streamsize old_precision = std::cout.precision();
		// std::cout << std::fixed << std::setprecision(15);
		// std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
		// std::cout.flags(old_flags);
		// std::cout.precision(old_precision);
	} else {
		--it;
		std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
		// 15桁精度表示用（レビュー時にコメントアウトを外す）
		// std::ios_base::fmtflags old_flags = std::cout.flags();
		// std::streamsize old_precision = std::cout.precision();
		// std::cout << std::fixed << std::setprecision(15);
		// std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
		// std::cout.flags(old_flags);
		// std::cout.precision(old_precision);
	}
}


/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_btc_conversion.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 by toruinoue              #+#    #+#                 */
/*   Updated: 2026/01/24 by toruinoue             ###   ########.fr           */
/*                                                                            */
/* ************************************************************************** */

/*

cat > test_btc_conversion.cpp

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cmath>

int main()
{
	const char* exchange_rate_str = "66063.56";
	const double btc_amount = 1000.0;
	
	char* endptr;
	
	// 文字列からstrtodでdoubleに変換
	double exchange_rate_double = std::strtod(exchange_rate_str, &endptr);
	
	// 文字列からstrtofでfloatに変換
	float exchange_rate_float = std::strtof(exchange_rate_str, &endptr);
	
	// 換算結果を計算
	double result_double = btc_amount * exchange_rate_double;
	double result_float = btc_amount * static_cast<double>(exchange_rate_float);
	
	// 差を計算
	double difference = std::abs(result_float - result_double);
	double relative_error = (result_double != 0.0) 
		? (difference / std::abs(result_double)) * 100.0 : 0.0;
	
	std::cout << std::fixed << std::setprecision(15);
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Bitcoin Exchange Rate Conversion Test" << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << std::endl;
	
	std::cout << "Input:" << std::endl;
	std::cout << "  BTC Amount: " << btc_amount << " BTC" << std::endl;
	std::cout << "  Exchange Rate (string): \"" << exchange_rate_str << "\"" << std::endl;
	std::cout << std::endl;
	
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	std::cout << std::left << std::setw(30) << "Type"
			  << std::right << std::setw(35) << "Exchange Rate"
			  << std::setw(35) << "Result (USD)" << std::endl;
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	
	std::cout << std::left << std::setw(30) << "strtod() -> double"
			  << std::right << std::setw(35) << exchange_rate_double
			  << std::setw(35) << result_double << std::endl;
	
	std::cout << std::left << std::setw(30) << "strtof() -> float"
			  << std::right << std::setw(35) << static_cast<double>(exchange_rate_float)
			  << std::setw(35) << result_float << std::endl;
	
	std::cout << std::endl;
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	std::cout << "Difference Analysis:" << std::endl;
	std::cout << "  Absolute Difference: " << difference << " USD" << std::endl;
	std::cout << "  Relative Error: " << relative_error << "%" << std::endl;
	std::cout << std::endl;
	
	// スケーリング手法で誤差を詳細に分析
	const char* dot_pos = std::strchr(exchange_rate_str, '.');
	double original_decimal = 0.0;
	if (dot_pos != NULL)
	{
		original_decimal = std::strtod(dot_pos, NULL);
	}
	
	long long original_scaled = static_cast<long long>(original_decimal * 1e15);
	
	long long int_double = static_cast<long long>(exchange_rate_double);
	double dec_double = exchange_rate_double - static_cast<double>(int_double);
	long long double_scaled = static_cast<long long>(dec_double * 1e15);
	
	long long int_float = static_cast<long long>(static_cast<double>(exchange_rate_float));
	double dec_float = static_cast<double>(exchange_rate_float) - static_cast<double>(int_float);
	long long float_scaled = static_cast<long long>(dec_float * 1e15);
	
	long long double_error = double_scaled - original_scaled;
	long long float_error = float_scaled - original_scaled;
	
	double double_error_scaled = static_cast<double>(double_error) / 1e15;
	double float_error_scaled = static_cast<double>(float_error) / 1e15;
	
	std::cout << "Detailed Error Analysis (10^15 Scaling Method):" << std::endl;
	std::cout << "  Original decimal part * 10^15: " << original_scaled << std::endl;
	std::cout << "  double decimal part * 10^15:   " << double_scaled 
			  << " (error: " << double_error << ")" << std::endl;
	std::cout << "  float decimal part * 10^15:    " << float_scaled 
			  << " (error: " << float_error << ")" << std::endl;
	std::cout << "  double error scaled: " << double_error_scaled << std::endl;
	std::cout << "  float error scaled:  " << float_error_scaled << std::endl;
	std::cout << std::endl;
	
	std::cout << "Impact on 1000 BTC conversion:" << std::endl;
	std::cout << "  Error in exchange rate (float): " << float_error_scaled << std::endl;
	std::cout << "  Error in result: " << difference << " USD" << std::endl;
	std::cout << "  Error ratio: " << (difference / std::abs(float_error_scaled)) << "x" << std::endl;
	std::cout << std::endl;
	
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Conclusion: Using double provides more accurate results for financial calculations." << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	
	return 0;
}


*/


