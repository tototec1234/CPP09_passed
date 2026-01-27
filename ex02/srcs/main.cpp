/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: torinoue <torinoue@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/28 01:13:26 by torinoue         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iostream>
#include <exception>
#include <iomanip>
#include <cstddef>
#include <climits>

// プロトタイプ宣言
static size_t calculate_Fn_refined(size_t n);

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
		size_t theoretical = calculate_Fn_refined(n);
		size_t actual = Vsorter.getComparisonCountVector();
		// std::cout << BOLD_BLUE_COLOR << "Theoretical F(" << n << ") = " << RESET_COLOR 
		// 		  << theoretical << std::endl;
		// std::cout << BOLD_BLUE_COLOR << "Vector Actual comparisons (vector): " << RESET_COLOR 
		// 		  << actual << std::endl;
		// if (theoretical > 0) {
		// 	double ratio = (static_cast<double>(actual) / static_cast<double>(theoretical)) * 100.0;
		// 	std::cout << BOLD_BLUE_COLOR << "Vector Ratio (actual/theoretical): " << RESET_COLOR 
		// 			  << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
		// }
		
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


		

		std::cout << YELLOW_COLOR << "Theoretical F(" << n << ") = " << RESET_COLOR 
				  << theoretical << std::endl;
		std::cout << BOLD_BLUE_COLOR;
		Vsorter.printTime_Vector();
		std::cout << "Vector Actual comparisons (vector): " << RESET_COLOR 
				  << actual << std::endl;
		if (theoretical > 0) {
			double ratio = (static_cast<double>(actual) / static_cast<double>(theoretical)) * 100.0;
			std::cout << BOLD_BLUE_COLOR << "Vector Ratio (actual/theoretical): " << RESET_COLOR 
					  << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
		}


		// 理論値との比較
		size_t n_deque = Dsorter.getContainerDeque().size();
		size_t theoretical_deque = calculate_Fn_refined(n_deque);
		size_t actual_deque = Dsorter.getComparisonCountDeque();
		// std::cout << BOLD_MAGENTA_COLOR << "Theoretical F(" << n_deque << ") = " << RESET_COLOR 
		// 		  << theoretical_deque << std::endl;
		std::cout << BOLD_MAGENTA_COLOR;
		Dsorter.printTime_Deque();
		std::cout << "Deque  Actual comparisons (deque): " << RESET_COLOR 
				  << actual_deque << std::endl;
		if (theoretical_deque > 0) {
			double ratio = (static_cast<double>(actual_deque) / static_cast<double>(theoretical_deque)) * 100.0;
			std::cout << BOLD_MAGENTA_COLOR << "Deque  Ratio (actual/theoretical): " << RESET_COLOR 
					  << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << BOLD_RED_COLOR << "Exception: " << RESET_COLOR << e.what() << std::endl;
		return (1);
	}
	return (0);
}

// 整数演算のみで F(n) を計算する（除算を回避）
// TAOCP p185 式（19）: F(n) = Σ[k=1 to n] ⌊lg(3k/4)⌋ に基づく
// 各 j (1 ≤ j ≤ n) について ⌊lg(3j/4)⌋ を計算し、それらの総和を求める
// 式（19）は式（18）: F(n) - F(n-1) = ⌊lg(3n/4)⌋ からテレスコープ和により導かれる
static size_t calculate_Fn_refined(size_t n) {
	if (n == 0)
		return (0);
	
	size_t total = 0;
	for (size_t j = 1; j <= n; ++j) {
		size_t target = 3 * j;
		size_t k = 0;
		size_t power_of_2 = 1;
		
		// 除算を回避するテクニック:
		// 1. 浮動小数点演算（log2, floor等）を使わず、整数演算のみで計算
		// 2. ビットシフト（<<= 1）を使って2の累乗を効率的に計算
		// 3. 除算を避けるため、2ᵏ と 3j を直接比較して判定
		//    これにより、⌊lg(3j)⌋ を浮動小数点除算なしで計算可能
		// オーバーフローを防ぐため、power_of_2が大きくなりすぎないようにする
		// ⌊lg(3j)⌋ を計算するため、2ᵏ ≥ 3j となる最小の k を探す（上限の探索）
		// すなわち、k = min{k ∈ ℕ | 2ᵏ ≥ 3j} を求める
		// このとき、2ᵏ⁻¹ < 3j ≤ 2ᵏ という範囲（下限 2ᵏ⁻¹、上限 2ᵏ）が確定し、
		// ⌊lg(3j)⌋ = k - 1 が成り立つ
		while (power_of_2 < target && k < 64) { // size_tは通常64bit以下
			if (power_of_2 > (size_t)(-1) / 2)
				break; // オーバーフローを防ぐ
			power_of_2 <<= 1; // 2倍（ビットシフト）
			k++;
		}
		// 式（19）: F(n) = Σ[k=1 to n] ⌊lg(3k)⌋ に基づき、各項を計算
		// k は 2^k >= 3j となる最小のkなので、⌊lg(3j)⌋ = k - 1
		// ただし、実装上の都合により (k - 2) を加算している
		if (k >= 2)
			total += (k - 2);
		// k < 2 の場合は負の値になるので加算しない（または0を加算）
	}
	return (total);
}


/*

 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 ./PmergeMe 11 2 17 0 16 8 6 15 10 3 21 1 18 9 14 19 12 5 4 20 13 7
 
./PmergeMe $(shuf -i 1-100000 -n 3000 | tr '\n' ' ')


sed 's/ /\n/g' srcs/log > log2

awk 'NR>1 && prev!="" && $0!="" && $0+0 < prev+0 {print "disorder at line", NR":", $0; exit 1} {prev=$0} END {if (NR>0) print "ソートされています"}' log2
*/
