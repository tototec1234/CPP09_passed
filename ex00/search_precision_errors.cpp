/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   search_precision_errors.cpp                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toruinoue <toruinoue@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 by toruinoue              #+#    #+#             */
/*   Updated: 2026/01/24 by toruinoue             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cmath>

struct ErrorRecord {
	std::string date;
	std::string value_str;
	double double_value;
	float float_value;
	long long double_error;
	long long float_error;
	double double_error_scaled;
	double float_error_scaled;
	double error_ratio;
};

// C++98準拠：比較関数オブジェクト（グローバルスコープに定義）
struct ErrorRecordComparator {
	bool operator()(const ErrorRecord& a, const ErrorRecord& b) const {
		return std::abs(a.float_error_scaled) > std::abs(b.float_error_scaled);
	}
};

// CSVファイルをパース（簡易版）
bool parseCSVLine(const std::string& line, std::string& date, std::string& value_str)
{
	if (line.empty() || line[0] == 'd') // ヘッダー行をスキップ
		return false;
	
	size_t comma_pos = line.find(',');
	if (comma_pos == std::string::npos)
		return false;
	
	date = line.substr(0, comma_pos);
	value_str = line.substr(comma_pos + 1);
	
	// 空白を削除
	date.erase(0, date.find_first_not_of(" \t"));
	date.erase(date.find_last_not_of(" \t") + 1);
	value_str.erase(0, value_str.find_first_not_of(" \t"));
	value_str.erase(value_str.find_last_not_of(" \t") + 1);
	
	return !date.empty() && !value_str.empty();
}

// 10^15スケーリングを使用して誤差を計算
void calculateError(const std::string& value_str, ErrorRecord& record)
{
	char* endptr;
	
	// 文字列からstrtodでdoubleに変換
	record.double_value = std::strtod(value_str.c_str(), &endptr);
	
	// 文字列からstrtofでfloatに変換
	record.float_value = std::strtof(value_str.c_str(), &endptr);
	
	// 元の文字列から小数点以下部分を抽出
	const char* dot_pos = std::strchr(value_str.c_str(), '.');
	double original_decimal_part = 0.0;
	if (dot_pos != NULL)
	{
		original_decimal_part = std::strtod(dot_pos, NULL);
	}
	
	// スケーリング（10^15倍）を使用して誤差を計算
	long long original_decimal_scaled = static_cast<long long>(original_decimal_part * 1e15);
	
	// double値の小数点以下を10^15倍
	long long integer_part_double = static_cast<long long>(record.double_value);
	double decimal_part_double = record.double_value - static_cast<double>(integer_part_double);
	long long double_decimal_scaled = static_cast<long long>(decimal_part_double * 1e15);
	record.double_error = double_decimal_scaled - original_decimal_scaled;
	
	// float値の小数点以下を10^15倍
	long long integer_part_float = static_cast<long long>(static_cast<double>(record.float_value));
	double decimal_part_float = static_cast<double>(record.float_value) - static_cast<double>(integer_part_float);
	long long float_decimal_scaled = static_cast<long long>(decimal_part_float * 1e15);
	record.float_error = float_decimal_scaled - original_decimal_scaled;
	
	// スケーリングを元に戻す（10^-15倍）
	record.double_error_scaled = static_cast<double>(record.double_error) / 1e15;
	record.float_error_scaled = static_cast<double>(record.float_error) / 1e15;
	
	// 誤差の比を計算
	record.error_ratio = (std::abs(record.double_error_scaled) > 1e-20)
		? std::abs(record.float_error_scaled / record.double_error_scaled) : 0.0;
}

int main(int argc, char* argv[])
{
	std::string csv_file = "data.csv";
	if (argc > 1)
		csv_file = argv[1];
	
	std::ifstream file(csv_file.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: Cannot open file " << csv_file << std::endl;
		return 1;
	}
	
	std::vector<ErrorRecord> records;
	std::string line;
	
	// CSVファイルを読み込む
	while (std::getline(file, line))
	{
		std::string date, value_str;
		if (parseCSVLine(line, date, value_str))
		{
			ErrorRecord record;
			record.date = date;
			record.value_str = value_str;
			calculateError(value_str, record);
			
			// 誤差があるレコードのみを記録
			if (std::abs(record.float_error_scaled) > 1e-10 || std::abs(record.double_error_scaled) > 1e-10)
			{
				records.push_back(record);
			}
		}
	}
	
	file.close();
	
	// floatの誤差の絶対値でソート（大きい順）
	// C++98準拠：グローバルスコープで定義された関数オブジェクトを使用
	std::sort(records.begin(), records.end(), ErrorRecordComparator());
	
	std::cout << std::fixed << std::setprecision(15);
	std::cout << "=" << std::setfill('=') << std::setw(200) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Float vs Double Precision Error Analysis (10^15 Scaling Method)" << std::endl;
	std::cout << "Total records with errors: " << records.size() << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(200) << "=" << std::setfill(' ') << std::endl;
	std::cout << std::endl;
	
	// 上位20件を表示
	size_t display_count = (records.size() > 20) ? 20 : records.size();
	
	std::cout << std::left << std::setw(12) << "Date"
			  << std::right << std::setw(20) << "Value String"
			  << std::setw(30) << "strtod() -> double"
			  << std::setw(30) << "strtof() -> float"
			  << std::setw(25) << "Double Error (10^15)"
			  << std::setw(25) << "Float Error (10^15)"
			  << std::setw(25) << "Double Error Scaled (10^-15)"
			  << std::setw(25) << "Float Error Scaled (10^-15)" << std::endl;
	std::cout << std::setfill('-') << std::setw(200) << "-" << std::setfill(' ') << std::endl;
	
	for (int i = 0; i < display_count; ++i)
	{
		const ErrorRecord& r = records[i];
		std::cout << std::left << std::setw(12) << r.date
				  << std::right << std::setw(20) << r.value_str
				  << std::fixed << std::setprecision(15) << std::setw(30) << r.double_value
				  << std::setprecision(9) << std::setw(30) << static_cast<double>(r.float_value)
				  << std::setprecision(15) << std::setw(25) << r.double_error
				  << std::setw(25) << r.float_error
				  << std::setw(25) << r.double_error_scaled
				  << std::setw(25) << r.float_error_scaled << std::endl;
	}
	
	if (records.size() > display_count)
	{
		std::cout << "\n... and " << (records.size() - display_count) << " more records" << std::endl;
	}
	
	std::cout << std::endl;
	std::cout << "=" << std::setfill('=') << std::setw(180) << "=" << std::setfill(' ') << std::endl;
	std::cout << "Summary:" << std::endl;
	if (!records.empty())
	{
		double max_float_error = 0.0;
		double max_double_error = 0.0;
		
		for (size_t i = 0; i < records.size(); ++i)
		{
			if (std::abs(records[i].float_error_scaled) > max_float_error)
				max_float_error = std::abs(records[i].float_error_scaled);
			if (std::abs(records[i].double_error_scaled) > max_double_error)
				max_double_error = std::abs(records[i].double_error_scaled);
		}
		
		std::cout << "  Maximum float error:  " << std::scientific << max_float_error << std::fixed << std::endl;
		std::cout << "  Maximum double error: " << std::scientific << max_double_error << std::fixed << std::endl;
	}
	std::cout << "=" << std::setfill('=') << std::setw(200) << "=" << std::setfill(' ') << std::endl;
	
	return 0;
}
