/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 21:47:08 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include "../includes/AnsiColor.hpp"
#include <iostream>
#include <exception>

int main(int argc, char **argv){
	
	if (argc < 2){
		std::cerr << BOLD_RED_COLOR << "Error" << RESET_COLOR << std::endl;
		return (1);
	}
	
	try
	{
		PmergeMe Vsorter(argv);
		std::cout << BOLD_BLUE_COLOR << "Vector Before: " << RESET_COLOR;
		// テンプレート版を直接使用（ラッパー不要）
		Vsorter.printContainer(Vsorter.getContainerVector());
		// ラッパー版（コメントアウト：テンプレート版を使用）
		// Vsorter.printContainer_Vector();
		std::cout << std::endl;
		Vsorter.sort_Vector();
		std::cout << BOLD_BLUE_COLOR << "Vector After: " << RESET_COLOR;
		Vsorter.printContainer(Vsorter.getContainerVector());
		// Vsorter.printContainer_Vector();
		std::cout << std::endl;
		Vsorter.printTime_Vector();
		Vsorter.printComparisonCount_Vector();
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << std::endl;
		PmergeMe Dsorter(argv);
		std::cout << BOLD_MAGENTA_COLOR << "Deque Before: " << RESET_COLOR;
		// テンプレート版を直接使用（ラッパー不要）
		Dsorter.printContainer(Dsorter.getContainerDeque());
		// ラッパー版（コメントアウト：テンプレート版を使用）
		// Dsorter.printContainer_Deque();
		std::cout << std::endl;
		Dsorter.sort_Deque();
		std::cout << BOLD_MAGENTA_COLOR << "DequeAfter: " << RESET_COLOR;
		Dsorter.printContainer(Dsorter.getContainerDeque());
		// Dsorter.printContainer_Deque();
		std::cout << std::endl;
		Dsorter.printTime_Deque();
		Dsorter.printComparisonCount_Deque(); 
	}
	catch (const std::exception& e)
	{
		std::cerr << BOLD_RED_COLOR << "Error" << RESET_COLOR << std::endl;
		return (1);
	}
}


/*

 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 
*/
