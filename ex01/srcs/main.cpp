/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 18:27:40 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "../includes/RPN.hpp"

/**
 * @brief Main function for Reverse Polish Notation calculator
 * 
 * スタックの特性（LIFO: Last In, First Out）が逆ポーランド記法の計算に最適
 * → std::stack(内部コンテナはlist)を使用
 * ex02では、stackとlistとmap以外を使う！
 * 
 * 設計方針:
 *  - main は「引数チェックと終了コードの管理」だけに責務を絞る
 *  - 実際のトークン分解 / スタック操作 / 演算ロジックは RPN クラス側に寄せる
 * こうしておくと、RPN クラスを単体テストしやすく、main の修正も最小限で済む。
 * 
 * 使用例: ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
 */

/* ************************************************************************** */
int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}

	RPN calculator;
	std::string expression(argv[1]);
	calculator.expEval(expression);

	return (0);
}

