/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 22:00:00 by torinoue          #+#    #+#             */
/*   Updated: 2026/01/27 19:44:59 by toruinoue        ###   ########.fr       */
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

/**
 * @brief Visualize stack contents with color codes (for debugging)
 * 
 * Displays the stack from bottom to top with visual formatting.
 * Uses color codes defined in RPN.hpp for better readability.
 */
void RPN::printStack(const std::string& context) const
{
	if (this->_stack.empty())
	{
		std::cout << CYAN_COLOR << "[Stack] " << RESET_COLOR;
		if (!context.empty())
			std::cout << YELLOW_COLOR << context << ": " << RESET_COLOR;
		std::cout << BOLD_RED_COLOR << "(empty)" << RESET_COLOR << std::endl;
		return;
	}

	// Create a temporary stack to reverse the order for display
	std::stack<int, std::list<int> > tempStack = this->_stack;
	std::list<int> displayList;

	// Copy stack to list (bottom to top order)
	while (!tempStack.empty())
	{
		displayList.push_front(tempStack.top());
		tempStack.pop();
	}

	// Display header
	std::cout << CYAN_COLOR << "[Stack] " << RESET_COLOR;
	if (!context.empty())
		std::cout << YELLOW_COLOR << context << ": " << RESET_COLOR;
	std::cout << GREEN_COLOR << "[" << RESET_COLOR;

	// Display stack contents
	std::list<int>::const_iterator it = displayList.begin();
	std::list<int>::const_iterator end = displayList.end();
	
	if (it != end)
	{
		// First element (bottom of stack)
		std::cout << BOLD_BLUE_COLOR << *it << RESET_COLOR;
		++it;
		
		// Remaining elements
		for (; it != end; ++it)
		{
			std::cout << GREEN_COLOR << ", " << RESET_COLOR;
			std::cout << BOLD_BLUE_COLOR << *it << RESET_COLOR;
		}
	}

	// Display top indicator
	std::cout << GREEN_COLOR << "] " << RESET_COLOR;
	std::cout << MAGENTA_COLOR << "(top: " << RESET_COLOR;
	std::cout << BOLD_YELLOW_COLOR << this->_stack.top() << RESET_COLOR;
	std::cout << MAGENTA_COLOR << ", size: " << RESET_COLOR;
	std::cout << BOLD_YELLOW_COLOR << this->_stack.size() << RESET_COLOR;
	std::cout << MAGENTA_COLOR << ")" << RESET_COLOR << std::endl;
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
			// this->printStack("After push " + std::string(1, exp[i]));  // Uncomment to visualize
		}
		// Process operator: pop two operands, calculate, push result
		else if (isOperator(exp[i]))
		{
			if (this->_stack.size() < 2)
			{
				std::cerr << "Error" << std::endl;
				exit(EXIT_FAILURE);
			}
			// this->printStack("Before operator " + std::string(1, exp[i]));  // Uncomment to visualize
			int rightOperand = this->_stack.top();  // First popped (right operand)
			this->_stack.pop();
			int leftOperand = this->_stack.top();   // Second popped (left operand)
			this->_stack.pop();
			// std::cout << CYAN_COLOR << "  → Popped: " << RESET_COLOR << BOLD_YELLOW_COLOR << leftOperand << RESET_COLOR << " " << BOLD_RED_COLOR << exp[i] << RESET_COLOR << " " << BOLD_YELLOW_COLOR << rightOperand << RESET_COLOR << std::endl;  // Uncomment to visualize
			res = applyOperator(rightOperand, leftOperand, exp[i]);
			// std::cout << CYAN_COLOR << "  → Result: " << RESET_COLOR << BOLD_GREEN_COLOR << res << RESET_COLOR << std::endl;  // Uncomment to visualize
			this->_stack.push(res);
			// this->printStack("After operator " + std::string(1, exp[i]));  // Uncomment to visualize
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

	// this->printStack("Final result");  // Uncomment to visualize

	// Print the final result
	std::cout << this->_stack.top() << std::endl;
}
