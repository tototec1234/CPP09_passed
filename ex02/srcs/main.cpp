/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 22:50:21 by toruinoue        ###   ########.fr       */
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
		// Vector版のソート処理
		PmergeMe Vsorter(argv);
		std::cout << BOLD_BLUE_COLOR << "Vector Before: " << RESET_COLOR;
		Vsorter.printContainer(Vsorter.getContainerVector());
		std::cout << std::endl;
		
		Vsorter.sort_Vector();
		std::cout << BOLD_BLUE_COLOR << "Vector After : " << RESET_COLOR;
		Vsorter.printContainer(Vsorter.getContainerVector());
		std::cout << std::endl;
		
		Vsorter.printTime_Vector();
		Vsorter.printComparisonCount_Vector();
		
		// VectorとDequeの結果を区切るための空行
		std::cout << std::endl  << "-----------------------------------------------------" << std::endl;
		
		// Deque版のソート処理
		PmergeMe Dsorter(argv);
		std::cout << BOLD_MAGENTA_COLOR << "Deque Before: " << RESET_COLOR;
		Dsorter.printContainer(Dsorter.getContainerDeque());
		std::cout << std::endl;
		
		Dsorter.sort_Deque();
		std::cout << BOLD_MAGENTA_COLOR << "DequeAfter  : " << RESET_COLOR;
		Dsorter.printContainer(Dsorter.getContainerDeque());
		std::cout << std::endl;
		
		Dsorter.printTime_Deque();
		Dsorter.printComparisonCount_Deque();
	}
	catch (const std::exception& e)
	{
		// デバッグ用：例外メッセージを表示（エラー発生箇所を特定するため）
		std::cerr << BOLD_RED_COLOR << e.what() << RESET_COLOR << std::endl;
		// 要件に従った表示（コメントアウト：デバッグ用に詳細メッセージを表示）
		// std::cerr << BOLD_RED_COLOR << "Error" << RESET_COLOR << std::endl;
		return (1);
	}
}


/*

 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 
*/
