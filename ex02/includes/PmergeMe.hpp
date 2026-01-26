/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 18:45:50 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <deque>
#include <ctime>
#include <algorithm>
#include <iterator>

struct IntPair{
	int first;
	int second;
};

class PmergeMe {
	private:
		std::vector<int> _container_vector;
		std::deque<int> _container_deque;
		
	clock_t _start_time_vector;
	clock_t _end_time_vector;
	clock_t _start_time_deque;
	clock_t _end_time_deque;
}

class BitcoinExchange
{
	private:
		std::map<std::string, float> _CoinsData;
	public:
		BitcoinExchange();
		~BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& copy);
		BitcoinExchange& operator=(const BitcoinExchange& in);
		
		void readDataCsv();

		void readParse(char *argv);
		bool checkDate(std::string date);
		float checkValue(std::string value);
		void findCalc(std::string date, float value);
};



#endif
