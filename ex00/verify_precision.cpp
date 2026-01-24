/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_precision.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 by toruinoue              #+#    #+#             */
/*   Updated: 2026/01/24 by toruinoue             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>

int main()
{
	// 差が大きい上位3つのレコード（文字列のみ）
	struct TestCase {
		const char* date;
		const char* value_str;
	} test_cases[] = {
		{"2021-10-21", "66063.56"},
		{"2021-01-05", "34046.67"},
		{"2021-02-10", "44878.17"}
	};

	std::cout << std::fixed << std::setprecision(15);
	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Float vs Double Precision Comparison Report" << std::endl;
	std::cout << "String to Number Conversion: strtod() vs strtof()" << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;
	std::cout << std::endl;

	for (int i = 0; i < 3; ++i)
	{
		const TestCase& tc = test_cases[i];
		char* endptr;
		
		// 文字列からstrtodでdoubleに変換（実際の実装と同じ方法）
		double double_value = std::strtod(tc.value_str, &endptr);
		
		// 文字列からstrtofでfloatに変換（実際の実装と同じ方法）
		float float_value = std::strtof(tc.value_str, &endptr);
		
		// 文字列から整数部分を抽出
		long long integer_part = static_cast<long long>(std::strtod(tc.value_str, NULL));
		
		// 元の文字列から小数点以下部分を抽出（文字列操作で正確に取得）
		const char* dot_pos = std::strchr(tc.value_str, '.');
		double original_decimal_part = 0.0;
		if (dot_pos != NULL)
		{
			// "."の後の部分を数値に変換
			original_decimal_part = std::strtod(dot_pos, NULL);
		}
		
		// 小数点以下を10^15倍した値（元の文字列から）
		long long original_decimal_scaled = static_cast<long long>(original_decimal_part * 1e15);
		
		// double値から整数部分を引いて小数点以下を10^15倍
		long long integer_part_double = static_cast<long long>(double_value);
		double decimal_part_double = double_value - static_cast<double>(integer_part_double);
		long long double_decimal_scaled = static_cast<long long>(decimal_part_double * 1e15);
		long long double_error = double_decimal_scaled - original_decimal_scaled;
		
		// float値から整数部分を引いて小数点以下を10^15倍
		long long integer_part_float = static_cast<long long>(static_cast<double>(float_value));
		double decimal_part_float = static_cast<double>(float_value) - static_cast<double>(integer_part_float);
		long long float_decimal_scaled = static_cast<long long>(decimal_part_float * 1e15);
		long long float_error = float_decimal_scaled - original_decimal_scaled;
		
		// 元の文字列からの誤差の差（floatの誤差 - doubleの誤差）
		// これにより、どちらがより正確かを比較できる
		// long long error_diff = float_error - double_error;  // コメントアウト
		
		// Error vs Originalの値を10^-15倍した値（実際の誤差）
		double double_error_scaled = static_cast<double>(double_error) / 1e15;
		double float_error_scaled = static_cast<double>(float_error) / 1e15;

		std::cout << "Test Case " << (i + 1) << ": " << tc.date << std::endl;
		std::cout << "Input String: \"" << tc.value_str << "\"" << std::endl;
		std::cout << "Original decimal part * 10^15: " << original_decimal_scaled << std::endl;
		std::cout << std::setfill('-') << std::setw(150) << "-" << std::setfill(' ') << std::endl;
		std::cout << std::left << std::setw(25) << "Type" 
				  << std::right << std::setw(30) << "Stored Value" 
				  << std::setw(25) << "Decimal * 10^15" 
				  << std::setw(25) << "Error vs Original" 
				  << std::setw(30) << "Error (scaled * 10^-15)" << std::endl;
				  // << std::setw(25) << "Error Diff (f-d)" << std::endl;  // コメントアウト
		std::cout << std::setfill('-') << std::setw(150) << "-" << std::setfill(' ') << std::endl;
		
		// double値は15桁で表示（doubleの精度範囲内）
		// 小数点位置を揃えるため、両方とも15桁で右寄せ表示
		std::cout << std::left << std::setw(25) << "strtod() -> double" 
				  << std::right << std::fixed << std::setprecision(15) << std::setw(30) << double_value 
				  << std::setw(25) << double_decimal_scaled
				  << std::setw(25) << double_error
				  << std::setw(30) << double_error_scaled << std::endl;
				  // << std::setw(25) << "-" << std::endl;  // コメントアウト
		
		// float値も15桁で表示（小数点位置を揃えるため）
		// 実際のfloatの精度は約9桁だが、小数点位置を揃えるために15桁で表示
		std::cout << std::left << std::setw(25) << "strtof() -> float" 
				  << std::right << std::fixed << std::setprecision(15) << std::setw(30) << static_cast<double>(float_value) 
				  << std::setw(25) << float_decimal_scaled
				  << std::setw(25) << float_error
				  << std::setw(30) << float_error_scaled << std::endl;
				  // << std::setw(25) << error_diff << std::endl;  // コメントアウト
		
		std::cout << std::endl;
		std::cout << "Note: The difference occurs because:" << std::endl;
		std::cout << "  1. Decimal strings may not be exactly representable in binary floating-point" << std::endl;
		std::cout << "  2. float has ~7 decimal digits of precision, double has ~15-17 digits" << std::endl;
		std::cout << "  3. strtof() converts directly from string to float, losing precision" << std::endl;
		std::cout << std::endl;
	}

	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Conclusion: Using strtod() (double) provides better precision than strtof() (float)" << std::endl;
	std::cout << "for Bitcoin exchange rate data when converting from string." << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;

	return 0;
}
