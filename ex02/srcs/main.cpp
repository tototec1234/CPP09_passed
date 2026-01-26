/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 18:30:38 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include "AnsiColor.hpp"
#include <iostream>
#include <exception>

int main(int argc, char **argv){
	
	if (argc < 2){
		std::cerr << "Error" << std::endl;
		return (1);
	}
	
	try
	{
		PmergeMe Vsorter(argv);
		std::cout << "Vector Before: ";
		Vsorter.printContainer_Vector();
		std::cout << std::endl;
		Vsorter.sort_Vector();
		std::cout << "Vector After: ";
		Vsorter.printContainer_Vector();
		std::cout << std::endl;
		Vsorter.printTime_Vector();
		Vsorter.printComparisonCount_Vector();
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << std::endl;
		PmergeMe Dsorter(argv);
		std::cout << "Deque Before: ";
		Dsorter.printContainer_Deque();
		std::cout << std::endl;
		Dsorter.sort_Deque();
		std::cout << "DequeAfter: ";
		Dsorter.printContainer_Deque();
		std::cout << std::endl;
		Dsorter.printTime_Deque();
		Dsorter.printComparisonCount_Deque(); 
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
}


/*

 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 
*/