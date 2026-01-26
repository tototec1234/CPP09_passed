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
		{"2021-10-21", "66063.56"},   // 最大誤差: float 0.0025, double -0.000000000002329
		{"2022-03-25", "44334.33"},   // 誤差: float -0.001875, double 0.000000000001746
		{"2022-03-22", "42372.67"}    // 誤差: float 0.001875, double -0.000000000001747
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
		
		// 元の文字列から小数点以下部分を抽出（文字列操作で正確に取得）
		const char* dot_pos = std::strchr(tc.value_str, '.');
		double original_decimal_part = 0.0;
		if (dot_pos != NULL)
		{
			// "."の後の部分を数値に変換
			original_decimal_part = std::strtod(dot_pos, NULL);
		}
		
		// スケーリング（Scaling）手法：小数点以下を10^15倍して整数として比較
		// 固定小数点表現への変換により、浮動小数点数の精度の違いを明確に可視化
		// 
		// 10^15を採用した根拠（10^17との比較）：
		// 1. doubleの精度は約15-17桁の10進数有効数字を持つが、実用的には15桁が安全
		// 2. 10^15倍：doubleの精度範囲内で誤差を正確に整数値化可能
		//    （例：誤差-0.000000000002329 → -2329として正確に表現）
		// 3. 10^17倍：doubleの精度限界に近く、丸め誤差の影響が大きくなる
		//    （例：誤差が-232840となり、10^15の場合より不正確）
		// 4. long long型の範囲（約±9×10^18）内で安全に扱える
		//    10^17倍でも範囲内だが、doubleの精度限界により意味のある精度向上は見込めない
		// 5. 10^2（小数点以下2桁のみ）では、浮動小数点数の内部表現の誤差を捉えられない
		// 
		// 結論：10^15は、doubleの精度を最大限活用しつつ、実用的で安全な選択
		// 
		// 小数点以下を10^15倍した値（元の文字列から）
		long long original_decimal_scaled = static_cast<long long>(original_decimal_part * 1e15);
		
		// double値から整数部分を引いて小数点以下を10^15倍（スケーリング）
		long long integer_part_double = static_cast<long long>(double_value);
		double decimal_part_double = double_value - static_cast<double>(integer_part_double);
		long long double_decimal_scaled = static_cast<long long>(decimal_part_double * 1e15);
		long long double_error = double_decimal_scaled - original_decimal_scaled;
		
		// float値から整数部分を引いて小数点以下を10^15倍（スケーリング）
		long long integer_part_float = static_cast<long long>(static_cast<double>(float_value));
		double decimal_part_float = static_cast<double>(float_value) - static_cast<double>(integer_part_float);
		long long float_decimal_scaled = static_cast<long long>(decimal_part_float * 1e15);
		long long float_error = float_decimal_scaled - original_decimal_scaled;
		
		// 元の文字列からの誤差の差（floatの誤差 - doubleの誤差）
		// これにより、どちらがより正確かを比較できる
		// long long error_diff = float_error - double_error;  // コメントアウト
		
		// スケーリングを元に戻す：10^-15倍して実際の誤差に変換
		// この値はdouble採用の強力な根拠となる：
		// - doubleの誤差は約10^-12オーダー（極めて小さい）
		// - floatの誤差は約10^-3オーダー（約10億倍大きい）
		double double_error_scaled = static_cast<double>(double_error) / 1e15;
		double float_error_scaled = static_cast<double>(float_error) / 1e15;
		
		// 誤差の比（floatの誤差がdoubleの何倍大きいか）
		double error_ratio = (std::abs(double_error_scaled) > 1e-20) 
			? std::abs(float_error_scaled / double_error_scaled) : 0.0;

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
		std::cout << "Error Analysis:" << std::endl;
		std::cout << "  double error: " << std::scientific << std::abs(double_error_scaled) << std::fixed << std::endl;
		std::cout << "  float error:  " << std::scientific << std::abs(float_error_scaled) << std::fixed << std::endl;
		std::cout << "  error ratio:  float is " << std::fixed << std::setprecision(1) << error_ratio 
				  << "x larger than double" << std::setprecision(15) << std::endl;
		std::cout << std::endl;
		std::cout << "Note: The difference occurs because:" << std::endl;
		std::cout << "  1. Decimal strings may not be exactly representable in binary floating-point" << std::endl;
		std::cout << "  2. float has ~7 decimal digits of precision, double has ~15-17 digits" << std::endl;
		std::cout << "  3. strtof() converts directly from string to float, losing precision" << std::endl;
		std::cout << "  4. The error_scaled values demonstrate why double is essential for precision" << std::endl;
		std::cout << std::endl;
	}

	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Conclusion: Using strtod() (double) provides better precision than strtof() (float)" << std::endl;
	std::cout << "for Bitcoin exchange rate data when converting from string." << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(120) << "=" << std::setfill(' ') << std::endl;

	return 0;
}
