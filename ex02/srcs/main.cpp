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
#include <cmath>
#include <climits>
#include <iomanip>
#include <cstddef>

// TAOCP Vol. 3, Section 5.3.1, p185 式（19）に基づく理論値計算
// F(n) = Σ[k=1 to n] ⌊lg(3k)⌋
// ただし、⌊lg(3k)⌋ = ⌊log₂(3k)⌋
// C++98準拠: size_tを使用（符号なし整数）
size_t calculate_TheoreticalFn(size_t n) {
	if (n == 0)
		return (0);
	if (n == 1)
		return (0);
	
	size_t total = 0;
	// C++98準拠: log2は標準ライブラリにないため、log(x) / log(2) で計算
	const double log2_base = std::log(2.0);
	for (size_t k = 1; k <= n; ++k) {
		// ⌊lg(3k)⌋ = ⌊log₂(3k)⌋ を計算
		// log₂(x) = log(x) / log(2)
		double log_val = std::log(3.0 * static_cast<double>(k)) / log2_base;
		size_t floor_log = static_cast<size_t>(std::floor(log_val));
		total += floor_log;
	}
	return (total);
}

// 補助関数: ⌊lg(3k)⌋ を整数演算のみで計算（より効率的）
// 2^m >= 3k となる最小のmを探し、m-1を返す
size_t floor_log2_3k(size_t k) {
	if (k == 0)
		return (0);
	
	// 3kの値を計算（オーバーフローに注意）
	// size_tは通常32bitまたは64bit
	size_t val = 3 * k;
	size_t m = 0;
	size_t power = 1;
	
	// 2^m >= val となる最小のmを探す
	// オーバーフローを防ぐため、powerが大きくなりすぎないようにする
	while (power < val && m < 64) { // size_tは通常64bit以下
		if (power > SIZE_MAX / 2)
			break; // オーバーフローを防ぐ
		power *= 2;
		m++;
	}
	
	// ⌊lg(3k)⌋ = m - 1 (2^m >= 3k のとき)
	if (power >= val)
		return (m > 0 ? m - 1 : 0);
	else
		return (m);
}

// より効率的な実装（整数演算のみ）
size_t calculate_TheoreticalFn_Efficient(size_t n) {
	if (n == 0)
		return (0);
	if (n == 1)
		return (0);
	
	size_t total = 0;
	for (size_t k = 1; k <= n; ++k) {
		total += floor_log2_3k(k);
	}
	return (total);
}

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
		
		// 理論値との比較
		size_t n = Vsorter.getContainerVector().size();
		size_t theoretical = calculate_TheoreticalFn_Efficient(n);
		size_t actual = Vsorter.getComparisonCountVector();
		std::cout << BOLD_BLUE_COLOR << "Theoretical F(" << n << ") = " << RESET_COLOR 
				  << theoretical << std::endl;
		std::cout << BOLD_BLUE_COLOR << "Actual comparisons (vector): " << RESET_COLOR 
				  << actual << std::endl;
		if (theoretical > 0) {
			double ratio = (static_cast<double>(actual) / static_cast<double>(theoretical)) * 100.0;
			std::cout << BOLD_BLUE_COLOR << "Ratio (actual/theoretical): " << RESET_COLOR 
					  << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
		}
		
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
		
		// 理論値との比較
		size_t n_deque = Dsorter.getContainerDeque().size();
		size_t theoretical_deque = calculate_TheoreticalFn_Efficient(n_deque);
		size_t actual_deque = Dsorter.getComparisonCountDeque();
		std::cout << BOLD_MAGENTA_COLOR << "Theoretical F(" << n_deque << ") = " << RESET_COLOR 
				  << theoretical_deque << std::endl;
		std::cout << BOLD_MAGENTA_COLOR << "Actual comparisons (deque): " << RESET_COLOR 
				  << actual_deque << std::endl;
		if (theoretical_deque > 0) {
			double ratio_deque = (static_cast<double>(actual_deque) / static_cast<double>(theoretical_deque)) * 100.0;
			std::cout << BOLD_MAGENTA_COLOR << "Ratio (actual/theoretical): " << RESET_COLOR 
					  << std::fixed << std::setprecision(2) << ratio_deque << "%" << std::endl;
		}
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
