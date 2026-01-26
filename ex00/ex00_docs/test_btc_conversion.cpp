/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_btc_conversion.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 by toruinoue              #+#    #+#             */
/*   Updated: 2026/01/24 by toruinoue             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cmath>

int main()
{
	const char* exchange_rate_str = "66063.56";
	const double btc_amount = 1000.0;
	
	char* endptr;
	
	// 文字列からstrtodでdoubleに変換
	double exchange_rate_double = std::strtod(exchange_rate_str, &endptr);
	
	// 文字列からstrtofでfloatに変換
	float exchange_rate_float = std::strtof(exchange_rate_str, &endptr);
	
	// 換算結果を計算
	double result_double = btc_amount * exchange_rate_double;
	double result_float = btc_amount * static_cast<double>(exchange_rate_float);
	
	// 差を計算
	double difference = std::abs(result_float - result_double);
	double relative_error = (result_double != 0.0) 
		? (difference / std::abs(result_double)) * 100.0 : 0.0;
	
	std::cout << std::fixed << std::setprecision(15);
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Bitcoin Exchange Rate Conversion Test" << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << std::endl;
	
	std::cout << "Input:" << std::endl;
	std::cout << "  BTC Amount: " << btc_amount << " BTC" << std::endl;
	std::cout << "  Exchange Rate (string): \"" << exchange_rate_str << "\"" << std::endl;
	std::cout << std::endl;
	
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	std::cout << std::left << std::setw(30) << "Type"
			  << std::right << std::setw(35) << "Exchange Rate"
			  << std::setw(35) << "Result (USD)" << std::endl;
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	
	std::cout << std::left << std::setw(30) << "strtod() -> double"
			  << std::right << std::setw(35) << exchange_rate_double
			  << std::setw(35) << result_double << std::endl;
	
	std::cout << std::left << std::setw(30) << "strtof() -> float"
			  << std::right << std::setw(35) << static_cast<double>(exchange_rate_float)
			  << std::setw(35) << result_float << std::endl;
	
	std::cout << std::endl;
	std::cout << std::setfill('-') << std::setw(100) << "-" << std::setfill(' ') << std::endl;
	std::cout << "Difference Analysis:" << std::endl;
	std::cout << "  Absolute Difference: " << difference << " USD" << std::endl;
	std::cout << "  Relative Error: " << relative_error << "%" << std::endl;
	std::cout << std::endl;
	
	// スケーリング手法で誤差を詳細に分析
	const char* dot_pos = std::strchr(exchange_rate_str, '.');
	double original_decimal = 0.0;
	if (dot_pos != NULL)
	{
		original_decimal = std::strtod(dot_pos, NULL);
	}
	
	long long original_scaled = static_cast<long long>(original_decimal * 1e15);
	
	long long int_double = static_cast<long long>(exchange_rate_double);
	double dec_double = exchange_rate_double - static_cast<double>(int_double);
	long long double_scaled = static_cast<long long>(dec_double * 1e15);
	
	long long int_float = static_cast<long long>(static_cast<double>(exchange_rate_float));
	double dec_float = static_cast<double>(exchange_rate_float) - static_cast<double>(int_float);
	long long float_scaled = static_cast<long long>(dec_float * 1e15);
	
	long long double_error = double_scaled - original_scaled;
	long long float_error = float_scaled - original_scaled;
	
	double double_error_scaled = static_cast<double>(double_error) / 1e15;
	double float_error_scaled = static_cast<double>(float_error) / 1e15;
	
	std::cout << "Detailed Error Analysis (10^15 Scaling Method):" << std::endl;
	std::cout << "  Original decimal part * 10^15: " << original_scaled << std::endl;
	std::cout << "  double decimal part * 10^15:   " << double_scaled 
			  << " (error: " << double_error << ")" << std::endl;
	std::cout << "  float decimal part * 10^15:    " << float_scaled 
			  << " (error: " << float_error << ")" << std::endl;
	std::cout << "  double error scaled: " << double_error_scaled << std::endl;
	std::cout << "  float error scaled:  " << float_error_scaled << std::endl;
	std::cout << std::endl;
	
	std::cout << "Impact on 1000 BTC conversion:" << std::endl;
	std::cout << "  Error in exchange rate (float): " << float_error_scaled << std::endl;
	std::cout << "  Error in result: " << difference << " USD" << std::endl;
	std::cout << "  Error ratio: " << (difference / std::abs(float_error_scaled)) << "x" << std::endl;
	std::cout << std::endl;
	
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Conclusion: Using double provides more accurate results for financial calculations." << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(100) << "=" << std::setfill(' ') << std::endl;
	
	return 0;
}
