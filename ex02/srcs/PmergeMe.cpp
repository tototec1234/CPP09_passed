/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/26 23:13:32 by toruinoue        ###   ########.fr       */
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
// Orthodox Canonical Form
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
// Ford-Johnson Algorithm - Vector
/* ************************************************************************** */
void PmergeMe::fordJohnsonSortVector(std::vector<int>& vec){
	if (vec.size() < 2)
		return;

	// ステップ1: ペアリングとペア内ソート
	int odd_element = -1;
	bool has_odd_element = (vec.size() % 2 != 0);
	std::vector<IntPair> pairs = createPairsAndSortVector(vec, odd_element, has_odd_element);

	// ステップ2: 大きい方の要素を再帰的にソート
	sortPairsByLargerElementsVector(pairs);

	// ステップ3: メインチェーンと保留要素のリストを作成
	std::pair<std::vector<int>, std::vector<int> > chain_and_pending = 
		buildMainChainAndPendingVector(pairs, odd_element, has_odd_element);
	std::vector<int>& main_chain = chain_and_pending.first;
	std::vector<int>& pending_elements = chain_and_pending.second;

	// ステップ4: 最適な順番での挿入
	if (!pending_elements.empty())
		main_chain.insert(main_chain.begin(), pending_elements[0]);

	std::vector<size_t> a_positions;
	for (size_t i = 0; i < pairs.size(); ++i)
		a_positions.push_back(i + 1);

	std::vector<size_t> insertion_order = generateInsertionOrderVector(pending_elements.size());
	insertPendingElementsVector(main_chain, pending_elements, insertion_order, a_positions, pairs);
	
	vec = main_chain;
}

/* ************************************************************************** */
// Ford-Johnson Algorithm - Deque
/* ************************************************************************** */
void PmergeMe::fordJohnsonSortDeque(std::deque<int>& deq){
	if (deq.size() < 2)
		return;

	// ステップ1: ペアリングとペア内ソート
	int odd_element = -1;
	bool has_odd_element = (deq.size() % 2 != 0);
	std::deque<IntPair> pairs = createPairsAndSortDeque(deq, odd_element, has_odd_element);

	// ステップ2: 大きい方の要素を再帰的にソート
	sortPairsByLargerElementsDeque(pairs);

	// ステップ3: メインチェーンと保留要素のリストを作成
	std::pair<std::deque<int>, std::deque<int> > chain_and_pending = 
		buildMainChainAndPendingDeque(pairs, odd_element, has_odd_element);
	std::deque<int>& main_chain = chain_and_pending.first;
	std::deque<int>& pending_elements = chain_and_pending.second;

	// ステップ4: 最適な順番での挿入
	if (!pending_elements.empty())
		main_chain.push_front(pending_elements[0]);

	std::deque<size_t> a_positions;
	for (size_t i = 0; i < pairs.size(); ++i)
		a_positions.push_back(i + 1);

	std::deque<size_t> insertion_order = generateInsertionOrderDeque(pending_elements.size());
	insertPendingElementsDeque(main_chain, pending_elements, insertion_order, a_positions, pairs);
	
	deq = main_chain;
}




/* ************************************************************************** */
// Ford-Johnson Algorithm - Vector (Helper Methods)
/* ************************************************************************** */
std::vector<IntPair> PmergeMe::createPairsAndSortVector(std::vector<int>& vec, int& odd_element, bool& has_odd_element)
{
	std::vector<IntPair> pairs;
	
	if (has_odd_element)
	{
		odd_element = vec.back();
		vec.pop_back();
	}

	for (size_t i = 0; i < vec.size(); i += 2)
	{
		IntPair p;
		
		_comparisonCountVector++;
		if (vec[i] > vec[i+1])
		{
			p.first = vec[i];
			p.second = vec[i+1];
		}
		else
		{
			p.first = vec[i+1];
			p.second = vec[i];
		}
		pairs.push_back(p);
	}
	
	return (pairs);
}

void PmergeMe::sortPairsByLargerElementsVector(std::vector<IntPair>& pairs)
{
	std::vector<int> larger_elements;
	for (size_t i = 0; i < pairs.size(); ++i)
		larger_elements.push_back(pairs[i].first);

	fordJohnsonSortVector(larger_elements);

	std::vector<IntPair> sorted_pairs;
	for (size_t i = 0; i < larger_elements.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == larger_elements[i])
			{
				sorted_pairs.push_back(pairs[j]);
				pairs[j].first = -1;
				break;
			}
		}
	}
	pairs = sorted_pairs;
}

std::pair<std::vector<int>, std::vector<int> > PmergeMe::buildMainChainAndPendingVector(
	const std::vector<IntPair>& pairs, int odd_element, bool has_odd_element)
{
	std::vector<int> main_chain;
	std::vector<int> pending_elements;
	main_chain.reserve(pairs.size() * 2 + 1);
	pending_elements.reserve(pairs.size() + 1);

	for (size_t i = 0; i < pairs.size(); ++i)
	{
		main_chain.push_back(pairs[i].first);
		pending_elements.push_back(pairs[i].second);
	}
	
	if (has_odd_element)
		pending_elements.push_back(odd_element);
	
	return (std::make_pair(main_chain, pending_elements));
}

std::vector<size_t> PmergeMe::generateInsertionOrderVector(size_t pending_size)
{
	std::vector<int> jacob_seq = generateJacobsthalSequenceVector(pending_size);
	std::vector<size_t> insertion_order;

	for (size_t k = 1; k < jacob_seq.size(); ++k)
	{
		int start = jacob_seq[k - 1];
		int end = jacob_seq[k];
		
		if (end > static_cast<int>(pending_size))
			end = pending_size;
		
		for (int i = end; i > start; --i)
			insertion_order.push_back(i - 1);
	}

	if (!jacob_seq.empty())
	{
		int last_jacob = jacob_seq.back();
		if (last_jacob < static_cast<int>(pending_size))
		{
			// 降順で追加（10, 9, 8, 7, 6, 5 ...の順番）
			for (int i = static_cast<int>(pending_size) - 1; i >= last_jacob; --i)
				insertion_order.push_back(i);
		}
	}
	
	return (insertion_order);
}

void PmergeMe::insertPendingElementsVector(
	std::vector<int>& main_chain,
	const std::vector<int>& pending_elements,
	const std::vector<size_t>& insertion_order,
	std::vector<size_t>& a_positions,
	const std::vector<IntPair>& pairs)
{
	(void)pairs; // 将来の拡張のために保持（現在は未使用）
	for (size_t idx = 0; idx < insertion_order.size(); ++idx)
	{
		size_t b_index = insertion_order[idx];
		if (b_index == 0)
			continue;
		
		int value_to_insert = pending_elements[b_index];
		size_t upper_bound_pos = a_positions[b_index - 1];
		size_t insert_index = binarySearchInsertionPointVector(main_chain, value_to_insert, upper_bound_pos + 1);
		
		main_chain.insert(main_chain.begin() + insert_index, value_to_insert);
		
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
size_t PmergeMe::binarySearchInsertionPointVector(const std::vector<int>& vec, int value, size_t end_pos){
	size_t left = 0;
	size_t right = end_pos;
	
	while (left < right)
	{
		size_t mid = left + (right - left) / 2;
		
		_comparisonCountVector++;
		if (vec[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	
	return (left);
}

/* ************************************************************************** */
// Ford-Johnson Algorithm - Deque (Helper Methods)
/* ************************************************************************** */
std::deque<IntPair> PmergeMe::createPairsAndSortDeque(std::deque<int>& deq, int& odd_element, bool& has_odd_element)
{
	std::deque<IntPair> pairs;
	
	if (has_odd_element)
	{
		odd_element = deq.back();
		deq.pop_back();
	}

	for (size_t i = 0; i < deq.size(); i += 2)
	{
		IntPair p;
		
		_comparisonCountDeque++;
		if (deq[i] > deq[i+1])
		{
			p.first = deq[i];
			p.second = deq[i+1];
		}
		else
		{
			p.first = deq[i+1];
			p.second = deq[i];
		}
		pairs.push_back(p);
	}
	
	return (pairs);
}

void PmergeMe::sortPairsByLargerElementsDeque(std::deque<IntPair>& pairs)
{
	std::deque<int> larger_elements;
	for (size_t i = 0; i < pairs.size(); ++i)
		larger_elements.push_back(pairs[i].first);

	fordJohnsonSortDeque(larger_elements);

	std::deque<IntPair> sorted_pairs;
	for (size_t i = 0; i < larger_elements.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == larger_elements[i])
			{
				sorted_pairs.push_back(pairs[j]);
				pairs[j].first = -1;
				break;
			}
		}
	}
	pairs = sorted_pairs;
}

std::pair<std::deque<int>, std::deque<int> > PmergeMe::buildMainChainAndPendingDeque(
	const std::deque<IntPair>& pairs, int odd_element, bool has_odd_element)
{
	std::deque<int> main_chain;
	std::deque<int> pending_elements;

	for (size_t i = 0; i < pairs.size(); ++i)
	{
		main_chain.push_back(pairs[i].first);
		pending_elements.push_back(pairs[i].second);
	}
	
	if (has_odd_element)
		pending_elements.push_back(odd_element);
	
	return (std::make_pair(main_chain, pending_elements));
}

std::deque<size_t> PmergeMe::generateInsertionOrderDeque(size_t pending_size)
{
	// Vector版の関数を使用（理由は上記のコメントを参照）
	std::vector<int> jacob_seq = generateJacobsthalSequenceVector(pending_size);
	std::deque<size_t> insertion_order;

	for (size_t k = 1; k < jacob_seq.size(); ++k)
	{
		int start = jacob_seq[k - 1];
		int end = jacob_seq[k];
		
		if (end > static_cast<int>(pending_size))
			end = pending_size;
		
		for (int i = end; i > start; --i)
			insertion_order.push_back(i - 1);
	}

	if (!jacob_seq.empty())
	{
		int last_jacob = jacob_seq.back();
		if (last_jacob < static_cast<int>(pending_size))
		{
			// 降順で追加（10, 9, 8, 7, 6, 5 ...の順番）
			for (int i = static_cast<int>(pending_size) - 1; i >= last_jacob; --i)
				insertion_order.push_back(i);
		}
	}
	
	return (insertion_order);
}

void PmergeMe::insertPendingElementsDeque(
	std::deque<int>& main_chain,
	const std::deque<int>& pending_elements,
	const std::deque<size_t>& insertion_order,
	std::deque<size_t>& a_positions,
	const std::deque<IntPair>& pairs)
{
	(void)pairs; // 将来の拡張のために保持（現在は未使用）
	for (size_t idx = 0; idx < insertion_order.size(); ++idx)
	{
		size_t b_index = insertion_order[idx];
		
		if (b_index == 0)
			continue;
		
		int value_to_insert = pending_elements[b_index];
		size_t upper_bound_pos = a_positions[b_index - 1];
		size_t insert_index = binarySearchInsertionPointDeque(main_chain, value_to_insert, upper_bound_pos + 1);
		
		main_chain.insert(main_chain.begin() + insert_index, value_to_insert);
		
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
size_t PmergeMe::binarySearchInsertionPointDeque(const std::deque<int>& deq, int value, size_t end_pos){
	size_t left = 0;
	size_t right = end_pos;
	
	while (left < right)
	{
		size_t mid = left + (right - left) / 2;
		
		_comparisonCountDeque++;
		if (deq[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	
	return (left);
}

/* ************************************************************************** */
// Jacobsthal数の定義
/* ************************************************************************** */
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
// Jacobsthal数生成
/* ************************************************************************** */
std::vector<int> PmergeMe::generateJacobsthalSequenceVector(int n){
	std::vector<int> jacob;
	if (n < 0)
		throw std::invalid_argument("Error");
	if (n == 0){
		jacob.push_back(0);
		return (jacob);
	}
	if (n == 1){
		jacob.push_back(1);
		return (jacob);
	}

	// 一般項による実装：J(k) = (2^k - (-1)^k) / 3
	// J(2)からJ(n)までを生成
	// 注意：kは正の整数なので、std::pow(2, k)とstd::pow(-1, k)は正確な値を返す
	// また、数学的に2^k - (-1)^kは常に3の倍数であるため、3で除算しても誤差は発生しない
	// ただし、kが非常に大きい場合（通常のFord-Johnsonアルゴリズムの範囲外）では
	// std::powの精度限界に達する可能性がある
	for (int k = 0; k <= n; k++)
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
// Public Interface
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

/* ************************************************************************** */
// Argument Parsing (Private Methods)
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
