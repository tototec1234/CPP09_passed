/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 19:48:18 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 19:12:56 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <cstdlib>
# include <cstring>
# include <stack>
# include <list>
# include <sstream>

/**
 * @brief Reverse Polish Notation (RPN) Calculator
 * 
 * スタックの特性（LIFO: Last In, First Out）が逆ポーランド記法の計算に最適
 * 
 * コンテナ設計:
 * - std::stack はコンテナアダプタなので、ここでは内部コンテナとして std::list<int> を指定している。
 * - 逆ポーランド記法の評価ロジック自体は LIFO の push/pop/top だけ使う設計で、
 *   list 固有の splice などのメソッドには一切依存していない。
 * - CPP09 のルール上「一度使ったコンテナは以降の課題で再利用しない」必要があるため、
 *   ex01 では list を消費し、ex02 では vector / deque を使う、というコンテナ配分の方針にしている。
 */
class RPN
{
	private:
		/**
		 * @brief Stack for RPN evaluation
		 * 
		 * std::list<int> を内部コンテナとして使用するスタック
		 * 逆ポーランド記法の評価中の中間結果を保持する
		 */
		std::stack<int, std::list<int> > _stack;

		/**
		 * @brief Check if character is a digit (0-9)
		 * @param c Character to check
		 * @return true if digit, false otherwise
		 */
		static bool isDigit(char c);

		/**
		 * @brief Check if character is a valid operator (+, -, *, /)
		 * @param c Character to check
		 * @return true if operator, false otherwise
		 */
		static bool isOperator(char c);

		/**
		 * @brief Perform arithmetic operation
		 * @param rightOperand First operand popped from stack (right-hand side)
		 * @param leftOperand Second operand popped from stack (left-hand side)
		 * @param op Operator character
		 * @return Result of operation
		 * @note Division by zero is handled with error message and exit
		 */
		int applyOperator(int rightOperand, int leftOperand, char op);

		/**
		 * @brief Visualize stack contents with color codes (for debugging)
		 * @param context Optional context string to display (e.g., "After push", "Before pop")
		 * 
		 * This method prints the current stack state in a visual format.
		 * Stack is displayed from bottom to top (as it appears in memory).
		 * Can be enabled/disabled via comments in evaluateExpression.
		 */
		void printStack(const std::string& context = "") const;

	public:
		RPN();
		RPN(const RPN& copy);
		RPN& operator=(const RPN& in);
		~RPN();

		/**
		 * @brief Evaluate Reverse Polish Notation expression
		 * @param exp Expression string to evaluate
		 * 
		 * Processes the RPN expression and prints the result.
		 * Handles errors (invalid tokens, insufficient operands, division by zero)
		 * by printing "Error" and exiting with EXIT_FAILURE.
		 */
		void evaluateExpression(const std::string& exp);
};

// ANSI Color Codes for Console Output
# define RESET_COLOR     "\033[0m"
# define RED_COLOR       "\033[31m"
# define GREEN_COLOR     "\033[32m"
# define YELLOW_COLOR    "\033[33m"
# define BLUE_COLOR      "\033[34m"
# define MAGENTA_COLOR   "\033[35m"
# define CYAN_COLOR      "\033[36m"
# define WHITE_COLOR     "\033[37m"

// Background Colors
# define BG_RED_COLOR    "\033[41m"
# define BG_GREEN_COLOR  "\033[42m"
# define BG_YELLOW_COLOR "\033[43m"
# define BG_BLUE_COLOR   "\033[44m"

// Bold Colors
# define BOLD_RED_COLOR    "\033[1;31m"
# define BOLD_GREEN_COLOR  "\033[1;32m"
# define BOLD_YELLOW_COLOR "\033[1;33m"
# define BOLD_BLUE_COLOR   "\033[1;34m"

#endif

