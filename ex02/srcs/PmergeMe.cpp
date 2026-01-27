/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 13:28:14 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <cctype>
#include <climits>

#include <algorithm>

/* ************************************************************************** */
//    ______           ______        _______ 
//   /  __  \         /      |      |   ____|
//  |  |  |  |       |  ,----'      |  |__   
//  |  |  |  |       |  |           |   __|  
//  |  `--'  |       |  `----.      |  |     
//   \______/         \______|      |__|     											
/* ************************************************************************** */

PmergeMe::PmergeMe() 
	: _startTimeVector(0), _endTimeVector(0)
	, _startTimeDeque(0), _endTimeDeque(0)
	, _comparisonCountVector(0), _comparisonCountDeque(0)
{}

PmergeMe::PmergeMe(char **av) 
	: _startTimeVector(0), _endTimeVector(0)
	, _startTimeDeque(0), _endTimeDeque(0)
	, _comparisonCountVector(0), _comparisonCountDeque(0)
{
	parseArguments(av);
}

PmergeMe::PmergeMe(const PmergeMe& src){
	*this = src;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& rhs){
	if (this != &rhs)
	{
		_containerVector = rhs._containerVector;
		_containerDeque = rhs._containerDeque;
		_startTimeVector = rhs._startTimeVector;
		_endTimeVector = rhs._endTimeVector;
		_startTimeDeque = rhs._startTimeDeque;
		_endTimeDeque = rhs._endTimeDeque;
		_comparisonCountVector = rhs._comparisonCountVector;
		_comparisonCountDeque = rhs._comparisonCountDeque;
	}
	return (*this);
}

PmergeMe::~PmergeMe(){}

/* ************************************************************************** */
//  __      __        _               
//  \ \    / /__  ___| |_ ___  _ __   
//   \ \  / / _ \/ __| __/ _ \| '__|  
//    \ \/ /  __/ (__| || (_) | |     
//     \__/ \___|\___|\__\___/|_|     
/* ************************************************************************** */

   
/* ************************************************************************** */
// Ford-Johnson Algorithm (Merge-Insertion Sort) - Vector
// TAOCP Vol 3, Section 5.3.1 "Minimum-Comparison Sorting" 準拠
/* ************************************************************************** */
void PmergeMe::fordJohnsonSortVector(std::vector<int>& sequenceVec){
	if (sequenceVec.size() < 2)
		return;
	/*
	以下、TAOCP の　	p185   日本語版p176　で実装（TAOCP Vol 3, Section 5.3.1準拠）
	 https://seriouscomputerist.atariverse.com/media/pdf/book/Art%20of%20Computer%20Programming%20-%20Volume%203%20(Sorting%20&%20Searching).pdf
	*/
	
	/* TAOCP p185 式（14）と式（15）について
	 * 
	 * 【式（14）】F(n) = ⌊n/2⌋ + F(⌊n/2⌋) + G(⌈n/2⌉)
	 * 
	 * F(n): n個の要素をmerge insertionでソートするのに必要な比較回数
	 * 
	 * 右辺の各項の意味：
	 * - ⌊n/2⌋: ステップ1（ペアリング）での比較回数
	 *            n個の要素を⌊n/2⌋個のペアに分割し、各ペア内で1回の比較を行う
	 * 
	 * - F(⌊n/2⌋): ステップ2（大きい方の要素を再帰的にソート）での比較回数
	 *               各ペアの大きい方の要素（⌊n/2⌋個）を再帰的にmerge insertionでソート
	 * 
	 * - G(⌈n/2⌉): ステップ3（pending elementsの挿入）での比較回数
	 *               各ペアの小さい方の要素（⌈n/2⌉個）をmain chainに挿入する際の比較回数
	 * 
	 * 【式（15）】G(m) = km - (t₀ + t₁ + ... + tₖ₋₁)
	 * 
	 * G(m): m個のpending elementsを挿入するのに必要な比較回数
	 * 
	 * パラメータの意味：
	 * - m: 挿入するpending elementsの個数（通常は⌈n/2⌉）
	 * - k: tₖ₋₁ ≤ m ≤ tₖ を満たす整数k
	 *      （tⱼはJacobsthal数列: t₀=0, t₁=1, t₂=3, t₃=5, t₄=11, ...）
	 * 
	 * 式の導出：
	 * - 各pending element bⱼを挿入する際、対応するaⱼの位置を上限として二分探索を行う
	 * - Jacobsthal順（t₁, t₂, t₃, ...の順）で挿入することで、比較回数を最小化
	 * - 部分和を計算することで、総比較回数が km - (t₀ + t₁ + ... + tₖ₋₁) と表される
	 * 
	 * これらの式により、merge insertionの比較回数の理論的上限が求められる。
	 */
		
	/* ステップ1: ペアリングとペア内ソート
	i) Make pairwise comparisons of  ⌊n/2⌋  disjoint  pairs of elements.
	  (If n  is  odd, leave  one element  out.) 
	*/
	int odd_element = -1;
	bool has_odd_element = (sequenceVec.size() % 2 != 0);
	std::vector<IntPair> int_pairs = makePairwiseComparisonsVector(sequenceVec, odd_element, has_odd_element);

	/* ステップ2: 大きい方の要素を再帰的にソート
	ii) the  ⌊n/2⌋  larger numbers,  found  in step  (i),  by merge insertion. 
	*/
	// 注: TAOCPでは「merge insertion」と表記されているが、このアルゴリズムは
	//     実際には「insertion（挿入）」を基本とする。マージソートとは異なり、
	//     分割した部分をマージするのではなく、pending elementsをmain chainに
	//     挿入する操作が中心である。名称の「merge」は、ペアリングと再帰的ソート
	//     の組み合わせを指すが、本質的な操作は「insertion」である。
	//     メソッド名は「Ford-Johnsonソート」を使用しているが、これはTAOCPの
	//     「merge insertion」と同じアルゴリズムを指す（Ford & Johnson, 1959）。
	sortLargerNumbersByFordJohnsonSortVector(int_pairs);

	/* ステップ3: main chain と pend の形成
	main chain (a₁, a₂, …): 各ペアの大きい方の要素
	pend (b₁, b₂, …): 各ペアの小さい方の要素
	iii)Name the elements a₁, a₂, …, a ⌊n/2⌋,  b₁,  b₂,  ... , b ⌊n/2⌋ as  in (7)
	,where a₁≤ a₂≤ …≤ a ⌊n/2⌋ and bᵢ≤ aᵢ for 1 ≤ i ≤ ⌊n/2⌋;

	*/
	
	/*
	₁
	*/
	std::pair<std::vector<int>, std::vector<int> > chain_and_pending = 
		extractMainChainAndPendingVector(int_pairs, odd_element, has_odd_element);
	std::vector<int>& main_chain = chain_and_pending.first;  // main chain (a₁, a₂, …)
	std::vector<int>& pending_elements = chain_and_pending.second;  // pend (b₁, b₂, …)

	/* ステップ4: pend の挿入（Jacobsthal順、TAOCP準拠）
	b₁ を先頭に挿入

	call b₁ and the a's the "main chain."
	*/
	if (!pending_elements.empty())
		main_chain.insert(main_chain.begin(), pending_elements[0]);

	std::vector<size_t> a_positions;
	for (size_t i = 0; i < int_pairs.size(); ++i)
		a_positions.push_back(i + 1);

	std::vector<size_t> insertion_order = generateJacobsthalInsertionOrderVector(pending_elements.size());
	insertPendingElementsVector(main_chain, pending_elements, insertion_order, a_positions, int_pairs);
	
	sequenceVec = main_chain;
}

/* ************************************************************************** */
// Ford-Johnson Algorithm - Vector (Helper Methods)
// TAOCP Vol 3, Section 5.3.1 準拠
/* ************************************************************************** */
std::vector<IntPair> PmergeMe::makePairwiseComparisonsVector(std::vector<int>& sequenceVec, int& odd_element, bool& has_odd_element)
{
	std::vector<IntPair> int_pairs;
	
	if (has_odd_element)
	{
		odd_element = sequenceVec.back();
		sequenceVec.pop_back();
	}

	for (size_t i = 0; i < sequenceVec.size(); i += 2)
	{
		IntPair p;
		
		_comparisonCountVector++;
		if (sequenceVec[i] > sequenceVec[i+1])
		{
			p.a_elements = sequenceVec[i];
			p.b_elements = sequenceVec[i+1];
		}
		else
		{
			p.a_elements = sequenceVec[i+1];
			p.b_elements = sequenceVec[i];
		}
		int_pairs.push_back(p);
	}
	
	return (int_pairs);
}

// 注: メソッド名は「Ford-Johnsonソート」を使用しているが、TAOCPでは
//     「merge insertion」と表記されている。これは同じアルゴリズムを指す
//     （Ford & Johnson, 1959）。TAOCPの用語との相違に注意。
void PmergeMe::sortLargerNumbersByFordJohnsonSortVector(std::vector<IntPair>& int_pairs)
{
	std::vector<int> larger_elements;
	for (size_t i = 0; i < int_pairs.size(); ++i)
		larger_elements.push_back(int_pairs[i].a_elements);

	// 大きい方の要素をFord-Johnsonソートでソート
	fordJohnsonSortVector(larger_elements);

	// ソート済みの larger_elements に対応する元のペアを再構築
	// 注: TAOCPでは、ステップ2で「Sort the ⌊n/2⌋ larger numbers」とあるが、
	//     ソート後のペアの再構築方法については明示的に説明されていない。
	//     これは実装の詳細であり、Ford-Johnsonソートの本質（比較回数の最小化）
	//     とは直接関係ない。線形探索によるマッチングは O(n²) だが、これは
	//     比較回数にはカウントされない（データの移動・再構築のコスト）。
	//     より効率的な方法（インデックスのマッピングなど）もあるが、
	//     現在の実装でもアルゴリズムの本質を損なうことはない。
	std::vector<IntPair> sorted_pairs;
	for (size_t i = 0; i < larger_elements.size(); ++i)
	{
		for (size_t j = 0; j < int_pairs.size(); ++j)
		{
			if (int_pairs[j].a_elements == larger_elements[i])
			{
				sorted_pairs.push_back(int_pairs[j]);
				// 使用済みマーカー: 同じペアが再度マッチしないように -1 を設定
				// 注意: この課題では正の整数のみを扱うため、-1 は安全なマーカーとして機能する
				int_pairs[j].a_elements = -1;
				break;
			}
		}
	}
	int_pairs = sorted_pairs;
}

// main chain (a₁, a₂, …) と pend (b₁, b₂, …) の形成（TAOCP準拠）
std::pair<std::vector<int>, std::vector<int> > PmergeMe::extractMainChainAndPendingVector(
	const std::vector<IntPair>& int_pairs, int odd_element, bool has_odd_element)
{
	std::vector<int> main_chain;  // main chain (a₁, a₂, …)
	std::vector<int> pending_elements;  // pend (b₁, b₂, …)
	main_chain.reserve(int_pairs.size() * 2 + 1);
	pending_elements.reserve(int_pairs.size() + 1);

	for (size_t i = 0; i < int_pairs.size(); ++i)
	{
		main_chain.push_back(int_pairs[i].a_elements);  // aᵢ
		pending_elements.push_back(int_pairs[i].b_elements);  // bᵢ
	}
	
	if (has_odd_element)
		pending_elements.push_back(odd_element);  // 奇数要素をpendに追加
	
	return (std::make_pair(main_chain, pending_elements));
}

// pend の挿入順序を生成（Jacobsthal順、TAOCP準拠）
// 代表的な挿入順: b₁, b₃, b₂, b₅, b₄, b₁₁, b₁₀, b₉, b₈, b₇, b₆, …
std::vector<size_t> PmergeMe::generateJacobsthalInsertionOrderVector(size_t pending_size)
{
	std::vector<int> jacob_seq = generateJacobsthalSequenceVector(pending_size);
	std::vector<size_t> insertion_order;

	for (size_t k = 1; k < jacob_seq.size(); ++k)
	{
		int start = jacob_seq[k - 1];
		int end = jacob_seq[k];
		
		if (end > static_cast<int>(pending_size))
			end = pending_size;
		
		// Jacobsthal順で降順に追加（例: b₅, b₄, b₃, b₂）
		for (int i = end; i > start; --i)
			insertion_order.push_back(i - 1);
	}

	if (!jacob_seq.empty())
	{
		int last_jacob = jacob_seq.back();
		if (last_jacob < static_cast<int>(pending_size))
		{
			// 残りのpendを降順で追加（例: b₁₀, b₉, b₈, b₇, b₆）
			for (int i = static_cast<int>(pending_size) - 1; i >= last_jacob; --i)
				insertion_order.push_back(i);
		}
	}
	
	return (insertion_order);
}

// pend (b₁, b₂, …) を main chain に二分探索で挿入（TAOCP準拠）
// 各 bᵢ は対応する aᵢ の位置を上限として二分探索を行う
void PmergeMe::insertPendingElementsVector(
	std::vector<int>& main_chain,
	const std::vector<int>& pending_elements,
	const std::vector<size_t>& insertion_order,
	std::vector<size_t>& a_positions,
	const std::vector<IntPair>& int_pairs)
{
	(void)int_pairs; // 将来の拡張のために保持（現在は未使用）
	for (size_t idx = 0; idx < insertion_order.size(); ++idx)
	{
		size_t b_index = insertion_order[idx];  // bᵢ のインデックス
		if (b_index == 0)
			continue;  // b₁ は既に先頭に挿入済み
		
		int value_to_insert = pending_elements[b_index];  // bᵢ の値
		size_t upper_bound_pos = a_positions[b_index - 1];  // aᵢ の位置（上限）
		size_t insert_index = binarySearchInsertionPointVector(main_chain, value_to_insert, upper_bound_pos + 1);
		
		main_chain.insert(main_chain.begin() + insert_index, value_to_insert);
		
		// a_positions を更新（挿入位置以降のインデックスをシフト）
		for (size_t i = 0; i < a_positions.size(); ++i)
		{
			if (a_positions[i] >= insert_index)
				a_positions[i]++;
		}
	}
}

/* ************************************************************************** */
// Binary Search - Vector
/* ************************************************************************** */
size_t PmergeMe::binarySearchInsertionPointVector(const std::vector<int>& sequenceVec, int value, size_t end_pos){
	size_t left = 0;
	size_t right = end_pos;
	
	while (left < right)
	{
		size_t mid = left + (right - left) / 2;
		
		_comparisonCountVector++;
		if (sequenceVec[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	
	return (left);
}

/* ************************************************************************** */
// ____                        
// |  _ \  ___  __ _ _   _  ___ 
// | | | |/ _ \/ _` | | | |/ _ \
// | |_| |  __/ (_| | |_| |  __/
// |____/ \___|\__, |\__,_|\___|
// 			   |_|        
/* ************************************************************************** */

/* ************************************************************************** */
// Ford-Johnson Algorithm (Merge-Insertion Sort) - Deque
// TAOCP Vol 3, Section 5.3.1 "Minimum-Comparison Sorting" 準拠
/* ************************************************************************** */
void PmergeMe::fordJohnsonSortDeque(std::deque<int>& sequenceDeque){
	if (sequenceDeque.size() < 2)
		return;

	/* TAOCP p185 式（14）と式（15）について
	 * 
	 * 【式（14）】F(n) = ⌊n/2⌋ + F(⌊n/2⌋) + G(⌈n/2⌉)
	 * 
	 * F(n): n個の要素をmerge insertionでソートするのに必要な比較回数
	 * 
	 * 右辺の各項の意味：
	 * - ⌊n/2⌋: ステップ1（ペアリング）での比較回数
	 *            n個の要素を⌊n/2⌋個のペアに分割し、各ペア内で1回の比較を行う
	 * 
	 * - F(⌊n/2⌋): ステップ2（大きい方の要素を再帰的にソート）での比較回数
	 *               各ペアの大きい方の要素（⌊n/2⌋個）を再帰的にmerge insertionでソート
	 * 
	 * - G(⌈n/2⌉): ステップ3（pending elementsの挿入）での比較回数
	 *               各ペアの小さい方の要素（⌈n/2⌉個）をmain chainに挿入する際の比較回数
	 * 
	 * 【式（15）】G(m) = km - (t₀ + t₁ + ... + tₖ₋₁)
	 * 
	 * G(m): m個のpending elementsを挿入するのに必要な比較回数
	 * 
	 * パラメータの意味：
	 * - m: 挿入するpending elementsの個数（通常は⌈n/2⌉）
	 * - k: tₖ₋₁ ≤ m ≤ tₖ を満たす整数k
	 *      （tⱼはJacobsthal数列: t₀=0, t₁=1, t₂=3, t₃=5, t₄=11, ...）
	 * 
	 * 式の導出：
	 * - 各pending element bⱼを挿入する際、対応するaⱼの位置を上限として二分探索を行う
	 * - Jacobsthal順（t₁, t₂, t₃, ...の順）で挿入することで、比較回数を最小化
	 * - 部分和を計算することで、総比較回数が km - (t₀ + t₁ + ... + tₖ₋₁) と表される
	 * 
	 * これらの式により、merge insertionの比較回数の理論的上限が求められる。
	 */

	// ステップ1: ペアリングとペア内ソート
	int odd_element = -1;
	bool has_odd_element = (sequenceDeque.size() % 2 != 0);
	std::deque<IntPair> int_pairs = makePairwiseComparisonsDeque(sequenceDeque, odd_element, has_odd_element);

	// ステップ2: 大きい方の要素を再帰的にソート
	// 注: TAOCPでは「merge insertion」と表記されているが、メソッド名は
	//     「Ford-Johnsonソート」を使用している。これはTAOCPの「merge insertion」
	//     と同じアルゴリズムを指す（Ford & Johnson, 1959）。
	sortLargerNumbersByFordJohnsonSortDeque(int_pairs);

	// ステップ3: main chain と pend の形成（TAOCP Vol 3, Section 5.3.1準拠）
	// main chain (a₁, a₂, …): 各ペアの大きい方の要素
	// pend (b₁, b₂, …): 各ペアの小さい方の要素
	std::pair<std::deque<int>, std::deque<int> > chain_and_pending = 
		extractMainChainAndPendingDeque(int_pairs, odd_element, has_odd_element);
	std::deque<int>& main_chain = chain_and_pending.first;  // main chain (a₁, a₂, …)
	std::deque<int>& pending_elements = chain_and_pending.second;  // pend (b₁, b₂, …)

	// ステップ4: pend の挿入（Jacobsthal順、TAOCP準拠）
	// b₁ を先頭に挿入
	if (!pending_elements.empty())
		main_chain.push_front(pending_elements[0]);

	std::deque<size_t> a_positions;
	for (size_t i = 0; i < int_pairs.size(); ++i)
		a_positions.push_back(i + 1);

	std::deque<size_t> insertion_order = generateJacobsthalInsertionOrderDeque(pending_elements.size());
	insertPendingElementsDeque(main_chain, pending_elements, insertion_order, a_positions, int_pairs);
	
	sequenceDeque = main_chain;
}

/* ************************************************************************** */
// Ford-Johnson Algorithm - Deque (Helper Methods)
// TAOCP Vol 3, Section 5.3.1 準拠
/* ************************************************************************** */
std::deque<IntPair> PmergeMe::makePairwiseComparisonsDeque(std::deque<int>& sequenceDeque, int& odd_element, bool& has_odd_element)
{
	std::deque<IntPair> int_pairs;
	
	if (has_odd_element)
	{
		odd_element = sequenceDeque.back();
		sequenceDeque.pop_back();
	}

	for (size_t i = 0; i < sequenceDeque.size(); i += 2)
	{
		IntPair p;
		
		_comparisonCountDeque++;
		if (sequenceDeque[i] > sequenceDeque[i+1])
		{
			p.a_elements = sequenceDeque[i];
			p.b_elements = sequenceDeque[i+1];
		}
		else
		{
			p.a_elements = sequenceDeque[i+1];
			p.b_elements = sequenceDeque[i];
		}
		int_pairs.push_back(p);
	}
	
	return (int_pairs);
}

// 注: メソッド名は「Ford-Johnsonソート」を使用しているが、TAOCPでは
//     「merge insertion」と表記されている。これは同じアルゴリズムを指す
//     （Ford & Johnson, 1959）。TAOCPの用語との相違に注意。
void PmergeMe::sortLargerNumbersByFordJohnsonSortDeque(std::deque<IntPair>& int_pairs)
{
	std::deque<int> larger_elements;
	for (size_t i = 0; i < int_pairs.size(); ++i)
		larger_elements.push_back(int_pairs[i].a_elements);

	fordJohnsonSortDeque(larger_elements);

	// ソート済みの larger_elements に対応する元のペアを再構築
	// 注: TAOCPでは、ステップ2で「Sort the ⌊n/2⌋ larger numbers」とあるが、
	//     ソート後のペアの再構築方法については明示的に説明されていない。
	//     これは実装の詳細であり、Ford-Johnsonソートの本質（比較回数の最小化）
	//     とは直接関係ない。線形探索によるマッチングは O(n²) だが、これは
	//     比較回数にはカウントされない（データの移動・再構築のコスト）。
	//     より効率的な方法（インデックスのマッピングなど）もあるが、
	//     現在の実装でもアルゴリズムの本質を損なうことはない。
	std::deque<IntPair> sorted_pairs;
	for (size_t i = 0; i < larger_elements.size(); ++i)
	{
		for (size_t j = 0; j < int_pairs.size(); ++j)
		{
			if (int_pairs[j].a_elements == larger_elements[i])
			{
				sorted_pairs.push_back(int_pairs[j]);
				// 使用済みマーカー: 同じペアが再度マッチしないように -1 を設定
				// 注意: この課題では正の整数のみを扱うため、-1 は安全なマーカーとして機能する
				int_pairs[j].a_elements = -1;
				break;
			}
		}
	}
	int_pairs = sorted_pairs;
}

// main chain (a₁, a₂, …) と pend (b₁, b₂, …) の形成（TAOCP準拠）
std::pair<std::deque<int>, std::deque<int> > PmergeMe::extractMainChainAndPendingDeque(
	const std::deque<IntPair>& int_pairs, int odd_element, bool has_odd_element)
{
	std::deque<int> main_chain;  // main chain (a₁, a₂, …)
	std::deque<int> pending_elements;  // pend (b₁, b₂, …)

	for (size_t i = 0; i < int_pairs.size(); ++i)
	{
		main_chain.push_back(int_pairs[i].a_elements);  // aᵢ
		pending_elements.push_back(int_pairs[i].b_elements);  // bᵢ
	}
	
	if (has_odd_element)
		pending_elements.push_back(odd_element);  // 奇数要素をpendに追加
	
	return (std::make_pair(main_chain, pending_elements));
}

// pend の挿入順序を生成（Jacobsthal順、TAOCP準拠）
// 代表的な挿入順: b₁, b₃, b₂, b₅, b₄, b₁₁, b₁₀, b₉, b₈, b₇, b₆, …
// 注意: Vector版の関数を使用（理由は上記のコメントを参照）
std::deque<size_t> PmergeMe::generateJacobsthalInsertionOrderDeque(size_t pending_size)
{
	std::vector<int> jacob_seq = generateJacobsthalSequenceVector(pending_size);
	std::deque<size_t> insertion_order;

	for (size_t k = 1; k < jacob_seq.size(); ++k)
	{
		int start = jacob_seq[k - 1];
		int end = jacob_seq[k];
		
		if (end > static_cast<int>(pending_size))
			end = pending_size;
		
		// Jacobsthal順で降順に追加（例: b₅, b₄, b₃, b₂）
		for (int i = end; i > start; --i)
			insertion_order.push_back(i - 1);
	}

	if (!jacob_seq.empty())
	{
		int last_jacob = jacob_seq.back();
		if (last_jacob < static_cast<int>(pending_size))
		{
			// 残りのpendを降順で追加（例: b₁₀, b₉, b₈, b₇, b₆）
			for (int i = static_cast<int>(pending_size) - 1; i >= last_jacob; --i)
				insertion_order.push_back(i);
		}
	}
	
	return (insertion_order);
}

// pend (b₁, b₂, …) を main chain に二分探索で挿入（TAOCP準拠）
// 各 bᵢ は対応する aᵢ の位置を上限として二分探索を行う
void PmergeMe::insertPendingElementsDeque(
	std::deque<int>& main_chain,
	const std::deque<int>& pending_elements,
	const std::deque<size_t>& insertion_order,
	std::deque<size_t>& a_positions,
	const std::deque<IntPair>& int_pairs)
{
	(void)int_pairs; // 将来の拡張のために保持（現在は未使用）
	for (size_t idx = 0; idx < insertion_order.size(); ++idx)
	{
		size_t b_index = insertion_order[idx];  // bᵢ のインデックス
		
		if (b_index == 0)
			continue;  // b₁ は既に先頭に挿入済み
		
		int value_to_insert = pending_elements[b_index];  // bᵢ の値
		size_t upper_bound_pos = a_positions[b_index - 1];  // aᵢ の位置（上限）
		size_t insert_index = binarySearchInsertionPointDeque(main_chain, value_to_insert, upper_bound_pos + 1);
		
		main_chain.insert(main_chain.begin() + insert_index, value_to_insert);
		
		// a_positions を更新（挿入位置以降のインデックスをシフト）
		for (size_t i = 0; i < a_positions.size(); ++i)
		{
			if (a_positions[i] >= insert_index)
				a_positions[i]++;
		}
	}
}

/* ************************************************************************** */
// Binary Search - Deque
/* ************************************************************************** */
size_t PmergeMe::binarySearchInsertionPointDeque(const std::deque<int>& sequenceDeque, int value, size_t end_pos){
	size_t left = 0;
	size_t right = end_pos;
	
	while (left < right)
	{
		size_t mid = left + (right - left) / 2;
		
		_comparisonCountDeque++;
		if (sequenceDeque[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	
	return (left);
}


/* ************************************************************************** */
//       _                 _         _   _           _ 
//      | | __ _  ___ ___ | |__  ___| |_| |__   __ _| |
//   _  | |/ _` |/ __/ _ \| '_ \/ __| __| '_ \ / _` | |
//  | |_| | (_| | (_| (_) | |_) \__ \ |_| | | | (_| | |
//   \___/ \__,_|\___\___/|_.__/|___/\__|_| |_|\__,_|_|
/* ************************************************************************** */
                                                    


/* ************************************************************************** */
// Jacobsthal数の定義
/* ************************************************************************** */
// 注意！！　P185　にもTAOCP　第5章のどこにも　Jacobsthal の名前は出てきません！！
// 
// J(0) = 0
// J(1) = 1
// J(n) = J(n-1) + 2J(n-2)  for n > 1
//
// J(2) = J(1) + 2J(0) = 1 + 2*0 = 1
// J(3) = J(2) + 2J(1) = 1 + 2*1 = 3
// J(4) = J(3) + 2J(2) = 3 + 2*1 = 5
// J(5) = J(4) + 2J(3) = 5 + 2*3 = 11
// J(6) = J(5) + 2J(4) = 11 + 2*5 = 21
// J(7) = J(6) + 2J(5) = 21 + 2*11 = 43
// J(8) = J(7) + 2J(6) = 43 + 2*21 = 85
// J(9) = J(8) + 2J(7) = 85 + 2*43 = 171
//
// 一般項 : J(n) = (1/3) * (2^n - (-1)^n)
// J(0) = (1/3) * (2^0 - (-1)^0) = (1/3) * (1 - 1) = 0
// J(1) = (1/3) * (2^1 - (-1)^1) = (1/3) * (2 - (-1)) = 1
// J(2) = (1/3) * (2^2 - (-1)^2) = (1/3) * (4 - 1) = 1
// J(3) = (1/3) * (2^3 - (-1)^3) = (1/3) * (8 - (-1)) = 3
// J(4) = (1/3) * (2^4 - (-1)^4) = (1/3) * (16 - 1) = 5
// J(5) = (1/3) * (2^5 - (-1)^5) = (1/3) * (32 - (-1)) = 11
// J(6) = (1/3) * (2^6 - (-1)^6) = (1/3) * (64 - 1) = 21

/* ************************************************************************** */
// Jacobsthal数生成 - Vector統一版
/* ************************************************************************** */
// 注意：Vector版とDeque版の両方のアルゴリズムで、Jacobsthal数列はstd::vectorを使用
// 理由：
// 1. Jacobsthal数列は補助的なデータ構造であり、ソートされる値そのもののコンテナではない
// 2. Jacobsthal数列の使用パターンは主にランダムアクセス（jacob_seq[k-1], jacob_seq[k]）
//    であり、Vectorの連続メモリ配置による高速なランダムアクセスが最適
// 3. Dequeはブロック分散メモリのため、ランダムアクセスでVectorより遅い
// 4. 課題書の要件「少なくとも2つの異なるコンテナを使用」は、
//    ソートされる値そのもののコンテナ（vector/deque）についてであり、
//    補助的なデータ構造（Jacobsthal数列）には適用されない
// 5. コードの重複を避け、保守性を向上させる

/* ************************************************************************** */
// Jacobsthal数生成
/* ************************************************************************** */
std::vector<int> PmergeMe::generateJacobsthalSequenceVector(int n){
	std::vector<int> jacob;
	if (n < 0)
		throw std::invalid_argument("Error");

	if (n == 0)							// We may set t₀ = 0 for convenience
	{
		jacob.push_back(0);
		return (jacob);
	}

	if (n == 1)							// Since t₁ =  1
	{
		jacob.push_back(1);
		return (jacob);
	}
										// and we find that 
	// tₖ = 2ᵏ - tₖ₋₁ = 2ᵏ - 2ᵏ⁻¹ + tₖ₋₂ = ... = 2ᵏ - 2ᵏ⁻¹ + ... + (-1)ᵏ2⁰
	// 									= (2ᵏ⁺¹ + (-1)ᵏ)/3										
	//										by summing a geometric series.
							
	// 一般項による実装：J(k) = (2^k - (-1)^k) / 3
	// J(2)からJ(n)までを生成
	// 注意：kは正の整数なので、std::pow(2, k)とstd::pow(-1, k)は正確な値を返す
	// また、数学的に2^k - (-1)^kは常に3の倍数であるため、3で除算しても誤差は発生しない
	// ただし、kが非常に大きい場合（通常のFord-Johnsonアルゴリズムの範囲外）では
	// std::powの精度限界に達する可能性がある
	for (int k = 0; k <= n; k++)		// We find that AAA by summing a geometric series.
	{
		jacob.push_back( (std::pow(2, k) - std::pow(-1, k)) / 3);
	}
	
	// 漸化式による実装：J(n) = J(n-1) + 2J(n-2)
	// 上記の一般項による実装と数学的に等価
	// jacob.push_back(0);
	// jacob.push_back(1);
	// int k = 2;        // 現在のインデックス（J(2)から開始）

	// while (k <= n)
	// {
	// 	jacob.push_back(jacob[k - 1] + 2 * jacob[k - 2]);
	// 	++k;
	// }
	return (jacob);
}

/* *********** Public Interface ********************************************* */
//   ____        _     _ _         ___       _             __                
//  |  _ \ _   _| |__ | (_) ___   |_ _|_ __ | |_ ___ _ __ / _| __ _  ___ ___ 
//  | |_) | | | | '_ \| | |/ __|   | || '_ \| __/ _ \ '__| |_ / _` |/ __/ _ \
//  |  __/| |_| | |_) | | | (__    | || | | | ||  __/ |  |  _| (_| | (_|  __/
//  |_|    \__,_|_.__/|_|_|\___|  |___|_| |_|\__\___|_|  |_|  \__,_|\___\___|
//                                                                           
/* ************************************************************************** */

void PmergeMe::sort_Vector(){
	_comparisonCountVector = 0;
	_startTimeVector = std::clock();
	fordJohnsonSortVector(_containerVector);
	_endTimeVector = std::clock();
}

void PmergeMe::sort_Deque(){
	_comparisonCountDeque = 0;
	_startTimeDeque = std::clock();
	fordJohnsonSortDeque(_containerDeque);
	_endTimeDeque = std::clock();
}

// アクセサメソッド（テンプレート版を使用するため）
const std::vector<int>& PmergeMe::getContainerVector() const{
	return (_containerVector);
}

const std::deque<int>& PmergeMe::getContainerDeque() const{
	return (_containerDeque);
}

void PmergeMe::printTime_Vector() const{
	double elapsed = static_cast<double>(_endTimeVector - _startTimeVector) / CLOCKS_PER_SEC * 1000000.0;
	std::cout << "Time to process a range of " << _containerVector.size()
			  << " elements with std::vector : "
			  << std::fixed << std::setprecision(5) << elapsed
			  << " us" << std::endl;
}

void PmergeMe::printTime_Deque() const{
	double elapsed = static_cast<double>(_endTimeDeque - _startTimeDeque) / CLOCKS_PER_SEC * 1000000.0;
	std::cout << "Time to process a range of " << _containerDeque.size()
			  << " elements with std::deque  : "
			  << std::fixed << std::setprecision(5) << elapsed
			  << " us" << std::endl;
}

void PmergeMe::printComparisonCount_Vector() const{
	std::cout << "Number of comparisons (vector): " << _comparisonCountVector << std::endl;
}

void PmergeMe::printComparisonCount_Deque() const{
	std::cout << "Number of comparisons (deque) : " << _comparisonCountDeque << std::endl;
}

size_t PmergeMe::getComparisonCountVector() const{
	return (_comparisonCountVector);
}

size_t PmergeMe::getComparisonCountDeque() const{
	return (_comparisonCountDeque);
}

/* *********** Argument Parsing (Private Methods) **************************** */
// 
//       _                                         _     ____                _             
//      / \   _ __ __ _ _   _ _ __ ___   ___ _ __ | |_  |  _ \ __ _ _ __ ___(_)_ __   __ _ 
//     / _ \ | '__/ _` | | | | '_ ` _ \ / _ \ '_ \| __| | |_) / _` | '__/ __| | '_ \ / _` |
//    / ___ \| | | (_| | |_| | | | | | |  __/ | | | |_  |  __/ (_| | |  \__ \ | | | | (_| |
//   /_/   \_\_|  \__, |\__,_|_| |_| |_|\___|_| |_|\__| |_|   \__,_|_|  |___/_|_| |_|\__, |
//                |___/                                                              |___/ 
/* ************************************************************************** */
void PmergeMe::parseArguments(char **av)
{
	std::string args_string;
	for (int i = 1; av[i]; i++)
	{
		args_string += av[i];
		if (av[i + 1])
			args_string += " ";
	}

	if (!isValidInput(args_string))
		throw std::invalid_argument("Error: validateInput failed");

	std::istringstream string_stream(args_string);
	std::string token;
	int value;
	
	while (string_stream >> token)
	{
		// 空のトークンをスキップ（防御的プログラミング）
		// 理論的にはistringstream >> tokenは空のトークンを返さないが、
		// ストリームの状態が不正な場合や将来の実装変更に対する防御として残す
		if (token.empty())
			continue;
		
		// 負の数や不正な文字列をチェック（防御的プログラミング）
		// isValidInputで既に検証済みだが、トークンレベルでの再検証により
		// コードの意図を明確にし、将来の実装変更に対する安全性を向上
		if (token[0] == '-' || token.find_first_not_of("0123456789") != std::string::npos)
			throw std::invalid_argument("Error: invalid token format");
		
		// longに変換して範囲チェック（オーバーフロー検出のため、C++98互換）
		std::istringstream token_stream(token);
		long long_value;
		if (!(token_stream >> long_value) || token_stream.peek() != EOF)
			throw std::invalid_argument("Error: token conversion failed");
		
		// 正の整数かつINT_MAX以下の範囲チェック
		if (long_value < 0 || long_value > INT_MAX)
			throw std::invalid_argument("Error: value out of range");
		
		value = static_cast<int>(long_value);
		_containerVector.push_back(value);
		_containerDeque.push_back(value);
	}
	
	// 空のコンテナチェック（防御的プログラミング）
	// isValidInputで数字の存在を確認済みだが、以下の理由でチェックを残す：
	// 1. 要件の明確化：少なくとも1つの整数が必要であることを明示
	// 2. 重複チェックの安全性：size_tは符号なし型のため、空のコンテナで
	//    sorted_clone.size() - 1 は非常に大きな値（オーバーフロー）となり、
	//    次のforループで予期しない動作を引き起こす可能性がある
	if (_containerVector.empty())
		throw std::invalid_argument("Error: empty container");
	
	// 重複チェック
	std::vector<int> sorted_clone = _containerVector;
	std::sort(sorted_clone.begin(), sorted_clone.end());
	for (size_t i = 0; i < sorted_clone.size() - 1; ++i)
	{
		if (sorted_clone[i] == sorted_clone[i+1])
			throw std::invalid_argument("Error: duplicate value found");
	}
}

bool PmergeMe::isValidInput(const std::string& str) const
{
	if (str.empty())
		return (false);
	// 数字とスペースのみを許可（負の数は"-"が付くから弾くことができる）
	if (str.find_first_not_of("0123456789 ") != std::string::npos)
		return (false);
	// スペースのみの文字列を拒否（少なくとも1つの数字が必要）
	if (str.find_first_of("0123456789") == std::string::npos)
		return (false);
	return (true);
}


/*


Math Symbols Copy and Paste
 https://www.symbols.com/math




*/
