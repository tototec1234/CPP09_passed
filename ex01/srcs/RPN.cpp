/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 19:13:13 by toruinoue        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

/* ************************************************************************** */
// Orthodox Canonical Form
/* ************************************************************************** */

RPN::RPN(){}

RPN::RPN(const RPN& src)
{
	this->_stack = src._stack;
}

RPN& RPN::operator=(const RPN& rhs)
{
	this->_stack = rhs._stack;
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
 *       - First popped value is rightOperand (right operand)
 *       - Second popped value is leftOperand (left operand)
 *       - Operation: leftOperand op rightOperand
 *         (e.g., for "3 4 +", we compute 3 + 4, not 4 + 3)
 * 
 * @note Division by zero is handled by printing "Error" and exiting
 */
int RPN::applyOperator(int rightOperand, int leftOperand, char op)
{
	if (op == '+')
		return (leftOperand + rightOperand);
	else if (op == '-')
		return (leftOperand - rightOperand);
	else if (op == '/')
	{
		if (rightOperand == 0)
		{
			std::cerr << "Error" << std::endl;
			exit(EXIT_FAILURE);
		}
		return (leftOperand / rightOperand);
	}
	else
		return (leftOperand * rightOperand);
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
void RPN::evaluateExpression(const std::string& exp)
{
	size_t i = 0;
	size_t exp_len;
	int res;

	exp_len = exp.length();
	while (i < exp_len)
	{
		// Skip whitespace characters
		while (i < exp_len && isspace(exp[i]))
			i++;
		
		// すべての文字を処理した場合は終了
		if (i >= exp_len)
			break;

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
			this->_stack.push(num);
		}
		// Process operator: pop two operands, calculate, push result
		else if (isOperator(exp[i]))
		{
			if (this->_stack.size() < 2)
			{
				std::cerr << "Error" << std::endl;
				exit(EXIT_FAILURE);
			}
			int rightOperand = this->_stack.top();  // First popped (right operand)
			this->_stack.pop();
			int leftOperand = this->_stack.top();   // Second popped (left operand)
			this->_stack.pop();
			res = applyOperator(rightOperand, leftOperand, exp[i]);
			this->_stack.push(res);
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
	if (this->_stack.size() != 1)
	{
		std::cerr << "Error" << std::endl;
		exit(EXIT_FAILURE);
	}

	// Print the final result
	std::cout << this->_stack.top() << std::endl;
}
