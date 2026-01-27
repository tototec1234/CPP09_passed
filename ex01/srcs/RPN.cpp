/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 18:28:36 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../includes/RPN.hpp"

/* ************************************************************************** */
// Orthodox Canonical Form
/* ************************************************************************** */

RPN::RPN(){}

RPN::RPN(const RPN& src)
{
	this->stack = src.stack;
}

RPN& RPN::operator=(const RPN& rhs)
{
	this->stack = rhs.stack;
	return (*this);
}

RPN::~RPN(){}

/* ************************************************************************** */
// Private Member Functions
/* ************************************************************************** */

/**
 * @brief Check if character is a digit (0-9)
 */
bool RPN::isDigit(char c)
{
	if (c >= '0' && c <= '9')
		return true;
	return false;
}

/**
 * @brief Check if character is a valid operator (+, -, *, /)
 */
bool RPN::isOperator(char c)
{
	if (c == '+' || c == '-' || c == '/' || c == '*')
		return true;
	return false; 
}

/**
 * @brief Perform arithmetic operation
 * 
 * @note In RPN, operands are popped in reverse order:
 *       - First popped value is 'a' (right operand)
 *       - Second popped value is 'b' (left operand)
 *       - Operation: b op a (e.g., for "3 4 +", we compute 3 + 4, not 4 + 3)
 * 
 * @note Division by zero is handled by printing "Error" and exiting
 */
int RPN::calcOperation(int a, int b, char op)
{
	if (op == '+')
		return (b+a);
	else if (op == '-')
		return (b-a);
	else if (op == '/')
	{
		if (a == 0)
		{
			std::cerr << "Error" << std::endl;
			exit(EXIT_FAILURE);
		}
		return (b/a);
	}
	else
		return (b*a);
}

/* ************************************************************************** */
// Public Member Functions
/* ************************************************************************** */

/**
 * @brief Evaluate Reverse Polish Notation expression
 * 
 * Algorithm:
 * 1. Iterate through each character in the expression
 * 2. Skip whitespace characters
 * 3. If digit: push to stack (only single digits 0-9 are allowed)
 * 4. If operator: pop two operands, perform operation, push result
 * 5. After processing, stack must contain exactly one value (the result)
 * 
 * Error conditions:
 * - Invalid token (not digit, operator, or whitespace)
 * - Insufficient operands for operator (stack size < 2)
 * - Division by zero (handled in calcOperation)
 * - Final stack size != 1 (too many or too few operands)
 * 
 * @param exp Expression string to evaluate
 */
void RPN::expEval(std::string exp)
{
	size_t i = 0;
	size_t exp_len;
	int res;

	exp_len = exp.length();
	while (i < exp_len)
	{
		// Skip whitespace characters
		while (isspace(exp[i]))
			i++;

		// Process digit: push to stack (only single digits 0-9 allowed)
		if (isDigit(exp[i]))
		{
			char tmp[2] = {exp[i], '\0'};
			int num = atoi(tmp);
			if (num >= 10)
			{
				std::cerr << "Error" << std::endl;
				exit(EXIT_FAILURE);
			}
			this->stack.push(num);
		}
		// Process operator: pop two operands, calculate, push result
		else if (isOperator(exp[i]))
		{
			if (this->stack.size() < 2)
			{
				std::cerr << "Error" << std::endl;
				exit(EXIT_FAILURE);
			}
			int a = this->stack.top();  // First popped (right operand)
			this->stack.pop();
			int b = this->stack.top();  // Second popped (left operand)
			this->stack.pop();
			res = calcOperation(a, b, exp[i]);
			this->stack.push(res);
		}
		// Invalid token
		else
		{
			std::cerr << "Error" << std::endl;
			exit(EXIT_FAILURE);
		}
		i++;
	}

	// Final validation: stack must contain exactly one value (the result)
	if (this->stack.size() != 1)
	{
		std::cerr << "Error" << std::endl;
		exit(EXIT_FAILURE);
	}

	// Print the final result
	std::cout << this->stack.top() << std::endl;
}
