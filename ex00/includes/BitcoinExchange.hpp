/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 19:48:18 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/24 14:53:53 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <map>
# include <cstdlib>
# include <string>
# include <ctime>
# include <cstring> 

class BitcoinExchange
{
	private:
	
		/**
		 * @brief Map storing Bitcoin exchange rate data
		 * 
		 * The subject describes the kind of input (float or positive integer), not the C++ type.
		 * We accept that input and compute with double for better precision.
		 * The program still only accepts floats or positive integers as input and shows correct results.
		 */
		std::map<std::string, double> _coinsData;

		bool isValidDate(const std::string& date) const;
		bool isValidValue(const std::string& value) const;
		void lookupAndPrint(const std::string& date, double value) const;

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();
		
	void loadDataCsv(const std::string& filename);
	void processInputFile(const char* path);
};

// ANSI Color Codes for Console Output
#define RESET_COLOR     "\033[0m"
#define RED_COLOR       "\033[31m"
#define GREEN_COLOR     "\033[32m"
#define YELLOW_COLOR    "\033[33m"
#define BLUE_COLOR      "\033[34m"
#define MAGENTA_COLOR   "\033[35m"
#define CYAN_COLOR      "\033[36m"
#define WHITE_COLOR     "\033[37m"

// Background Colors
#define BG_RED_COLOR    "\033[41m"
#define BG_GREEN_COLOR  "\033[42m"
#define BG_YELLOW_COLOR "\033[43m"
#define BG_BLUE_COLOR   "\033[44m"

// Bold Colors
#define BOLD_RED_COLOR    "\033[1;31m"
#define BOLD_GREEN_COLOR  "\033[1;32m"
#define BOLD_YELLOW_COLOR "\033[1;33m"
#define BOLD_BLUE_COLOR   "\033[1;34m"

#endif
