/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 22:05:25 by toruinoue        ###   ########.fr       */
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
	int a_elements;  // main chain (a₁, a₂, …): 各ペアの大きい方の要素
	int b_elements;  // pend (b₁, b₂, …): 各ペアの小さい方の要素
};

class PmergeMe {
public:
	PmergeMe();
	PmergeMe(char **av);
	PmergeMe(const PmergeMe& src);
	~PmergeMe();

	PmergeMe& operator=(const PmergeMe& rhs);

	void sort_Vector();
	void sort_Deque();
	
	// テンプレート化された出力メソッド
	// 理由：課題書の推奨事項「avoid using a generic function」はソートアルゴリズム（algorithm）についてであり、
	// 出力メソッドはソートアルゴリズムとは無関係な補助的な機能であるため、テンプレート化しても問題ない
	// また、出力メソッドは順次アクセスのみでコンテナの特性を活用する必要がないため、
	// テンプレート化によりコードの重複を避け、保守性を向上させる
	
	// テンプレート版
	template<typename Container>
	void printContainer(const Container& container) const;
	
	// コンテナへのアクセス（テンプレート版を使用するため）
	const std::vector<int>& getContainerVector() const;
	const std::deque<int>& getContainerDeque() const;
	
	void printTime_Vector() const;
	void printTime_Deque() const;
	void printComparisonCount_Vector() const;
	void printComparisonCount_Deque() const;

private:
	// メンバー変数
	std::vector<int> _containerVector;
	std::deque<int> _containerDeque;
	
	clock_t _startTimeVector;
	clock_t _endTimeVector;
	clock_t _startTimeDeque;
	clock_t _endTimeDeque;
	
	size_t _comparisonCountVector;
	size_t _comparisonCountDeque;

	// プライベートメソッド（Ford-Johnsonアルゴリズム関連）
	static std::vector<int> generateJacobsthalSequenceVector(int n);
	
	// Vector用
	void fordJohnsonSortVector(std::vector<int>& vec);
	size_t binarySearchInsertionPointVector(const std::vector<int>& vec, int value, size_t end_pos);
	
	// Vector用ヘルパーメソッド（Ford-Johnsonアルゴリズムの各ステップ）
	std::vector<IntPair> createPairsAndSortVector(std::vector<int>& vec, int& odd_element, bool& has_odd_element);
	void sortPairsByLargerElementsVector(std::vector<IntPair>& int_pairs);
	std::pair<std::vector<int>, std::vector<int> > buildMainChainAndPendingVector(
		const std::vector<IntPair>& int_pairs, int odd_element, bool has_odd_element);
	std::vector<size_t> generateInsertionOrderVector(size_t pending_size);
	void insertPendingElementsVector(
		std::vector<int>& main_chain,
		const std::vector<int>& pending_elements,
		const std::vector<size_t>& insertion_order,
		std::vector<size_t>& a_positions,
		const std::vector<IntPair>& int_pairs);

	// Deque用
	void fordJohnsonSortDeque(std::deque<int>& deq);
	size_t binarySearchInsertionPointDeque(const std::deque<int>& deq, int value, size_t end_pos);
	
	// Deque用ヘルパーメソッド（Ford-Johnsonアルゴリズムの各ステップ）
	std::deque<IntPair> createPairsAndSortDeque(std::deque<int>& deq, int& odd_element, bool& has_odd_element);
	void sortPairsByLargerElementsDeque(std::deque<IntPair>& int_pairs);
	std::pair<std::deque<int>, std::deque<int> > buildMainChainAndPendingDeque(
		const std::deque<IntPair>& int_pairs, int odd_element, bool has_odd_element);
	std::deque<size_t> generateInsertionOrderDeque(size_t pending_size);
	void insertPendingElementsDeque(
		std::deque<int>& main_chain,
		const std::deque<int>& pending_elements,
		const std::deque<size_t>& insertion_order,
		std::deque<size_t>& a_positions,
		const std::deque<IntPair>& int_pairs);

	// プライベートメソッド（引数解析関連：コンストラクタでのみ使用）
	void parseArguments(char **av);
	bool isValidInput(const std::string& str) const;
};

// テンプレート関数の実装（ヘッダーファイルに実装が必要）
// 理由：テンプレート関数はコンパイル時にインスタンス化されるため、実装をヘッダーファイルに記述する必要がある
// 課題書の要件「avoid using a generic function」はソートアルゴリズム（algorithm）についてであり、
// 出力メソッドはソートアルゴリズムとは無関係な補助的な機能であるため、テンプレート化しても問題ない
template<typename Container>
void PmergeMe::printContainer(const Container& container) const
{
	// 順次アクセスのみでコンテナの特性を活用する必要がないため、
	// テンプレート化によりコードの重複を避け、保守性を向上させる
	for (typename Container::const_iterator it = container.begin(); it != container.end(); ++it)
		std::cout << *it << " ";
}

#endif
