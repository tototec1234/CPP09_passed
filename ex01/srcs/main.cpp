/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 19:43:29 by toruinoue        ###   ########.fr       */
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
	calculator.evaluateExpression(expression);

	return (0);
}

/*
 課題書のテストケース
 ====================
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
42
./RPN "7 7 * 7 -"
42

【入力】    7       7       * 7       -
           ↓       ↓       ↓       ↓       ↓
       [     ] [     ] [     ] [     ] [     ]
       [     ] [  7  ] [     ] [  7  ] [     ]
       [  7  ] [  7  ] [  49 ] [  49 ] [  42 ]
       ------- ------- ------- ------- -------
ステップ:  (1)     (2)     (3)     (4)     (5)
 操作  : Push    Push    7×7     Push    49-7






./RPN "1 2 * 2 / 2 * 2 4 - +"
0
./RPN "(1 + 1)"
Error

エッジケースのテスト
 ====================
 
 ゼロ除算
./RPN "5 0 /"
Error
./RPN "1 2 3 0 / +"
Error

 スタック不足（演算子に対してオペランドが足りない）
./RPN "+"
Error
./RPN "1 +"
Error
./RPN "1 2 + +"
Error
 
 スタックに値が残る（計算後、スタックに複数の値が残る）
./RPN "1 2 3"
Error
./RPN "1 2 3 +"
Error
./RPN "1 2 + 3"
Error
 
 空の文字列・スペースのみ
./RPN ""
Error
./RPN "   "
Error
./RPN "		"
Error
 
 無効な文字（数字でも演算子でもない）
./RPN "1 2 a +"
Error
./RPN "1 2 + @"
Error
./RPN "1.5 2 +"
Error
 
 複数桁の数字（課題では1桁のみ許可）
./RPN "10 2 +"
Error
./RPN "1 20 +"
Error
./RPN "123 456 +"
Error
 
 単一の数字のみ（演算子なし）
./RPN "5"
5
./RPN "0"
0
./RPN "9"
9
 
 演算子のみ（オペランドなし）
./RPN "*"
Error
./RPN "/ - +"
Error
 
 ゼロを含む計算
./RPN "0 5 +"
5
./RPN "5 0 +"
5
./RPN "0 0 +"
0
./RPN "9 0 *"
0
 
 連続する演算子
./RPN "1 2 + 3 + 4 +"
10
./RPN "8 2 / 2 /"
2
./RPN "1 2 3 4 + + +"
10
 
 複雑な計算
./RPN "9 8 7 * *"
504
./RPN "9 1 - 8 *"
64
./RPN "5 5 5 + +"
15
 
 スペースのバリエーション
./RPN "1 2+"
Error
./RPN "1+2"
Error
./RPN "1	2	+"
3
./RPN "  1   2   +   "
3
 
 括弧などの無効な記号
./RPN "1 ( 2 + )"
Error
./RPN "[ 1 2 + ]"
Error
./RPN "{ 1 2 + }"
Error
 
*/
