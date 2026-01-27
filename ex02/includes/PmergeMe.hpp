/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 04:40:19 by toruinoue        ###   ########.fr       */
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

// "PmergeMe" = "Pair Merge Me" だとおもう
// Ford-Johnsonソート（Merge Insertion）の特徴を反映：
// - Pair: 要素をペアに分割（ペアリング）
// - Merge: マージ的な操作（実際には挿入が中心だが、マージ的な側面もある）
// - Me: ソート対象（「私をソートして」という意味）
// この命名は、アルゴリズムの本質（ペアリング→再帰的ソート→挿入）を端的に表現している。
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
	
	// ゲッターメソッド（比較回数）
	size_t getComparisonCountVector() const;
	size_t getComparisonCountDeque() const;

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
	void fordJohnsonSortVector(std::vector<int>& sequenceVec);
	size_t binarySearchInsertionPointVector(const std::vector<int>& sequenceVec, int value, size_t end_pos);
	
	// Vector用ヘルパーメソッド（Ford-Johnsonアルゴリズムの各ステップ）
	std::vector<IntPair> makePairwiseComparisonsVector(std::vector<int>& sequenceVec, int& odd_element, bool& has_odd_element);
	void sortLargerNumbersByFordJohnsonSortVector(std::vector<IntPair>& int_pairs);
	std::pair<std::vector<int>, std::vector<int> > extractMainChainAndPendingVector(
		const std::vector<IntPair>& int_pairs, int odd_element, bool has_odd_element);
	std::vector<size_t> generateJacobsthalInsertionOrderVector(size_t pending_size);
	void insertPendingElementsVector(
		std::vector<int>& main_chain,
		const std::vector<int>& pending_elements,
		const std::vector<size_t>& insertion_order,
		std::vector<size_t>& a_positions,
		const std::vector<IntPair>& int_pairs);

	// Deque用
	void fordJohnsonSortDeque(std::deque<int>& sequenceDeque);
	size_t binarySearchInsertionPointDeque(const std::deque<int>& sequenceDeque, int value, size_t end_pos);
	
	// Deque用ヘルパーメソッド（Ford-Johnsonアルゴリズムの各ステップ）
	std::deque<IntPair> makePairwiseComparisonsDeque(std::deque<int>& sequenceDeque, int& odd_element, bool& has_odd_element);
	void sortLargerNumbersByFordJohnsonSortDeque(std::deque<IntPair>& int_pairs);
	std::pair<std::deque<int>, std::deque<int> > extractMainChainAndPendingDeque(
		const std::deque<IntPair>& int_pairs, int odd_element, bool has_odd_element);
	std::deque<size_t> generateJacobsthalInsertionOrderDeque(size_t pending_size);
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

/* ************************************************************************** */
// 一般的なマージソートとFord-Johnsonソートの主な違い
/* ************************************************************************** */
//
// ───────────────────────────────────────────────────────────────────────────
// 項目                      一般的なマージソート              Ford-Johnsonソート
// ───────────────────────────────────────────────────────────────────────────
// 再帰の目的                 配列を2分割してソート            ペアの大きい方の要素をソート
// ───────────────────────────────────────────────────────────────────────────
// 分割方法                   中央で分割（n/2, n/2）          ペアの大きい方を抽出（n/2個）
// ───────────────────────────────────────────────────────────────────────────
// 再帰後の処理               2つのソート済み部分をマージ      ペアを再構築して挿入
// ───────────────────────────────────────────────────────────────────────────
// アルゴリズムの本質         分割統治法（Divide & Conquer）   ペアリング→再帰→挿入
// ───────────────────────────────────────────────────────────────────────────

#endif
