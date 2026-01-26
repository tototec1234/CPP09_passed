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



#endif
