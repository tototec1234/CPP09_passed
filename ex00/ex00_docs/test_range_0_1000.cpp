#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cmath>

int main()
{
    std::cout << "=== 0-1000範囲での誤差検証 ===" << std::endl;
    std::cout << std::fixed << std::setprecision(15);
    
    // テストケース: 0-1000の範囲で誤差が大きい可能性がある値
    const char* test_values[] = {
        "999.99",   // 最大値に近い
        "500.50",   // 中間値
        "100.25",   // 小さい値
        "0.01",     // 最小値に近い
        "1000.0",   // 最大値（整数）
        "0.0"       // 最小値（整数）
    };
    
    std::cout << "\nValue Range: 0-1000 (float or positive integer)" << std::endl;
    std::cout << std::setfill('-') << std::setw(120) << "-" << std::setfill(' ') << std::endl;
    std::cout << std::left << std::setw(15) << "Input"
              << std::right << std::setw(30) << "strtod() -> double"
              << std::setw(30) << "strtof() -> float"
              << std::setw(25) << "Float Error"
              << std::setw(25) << "Relative Error" << std::endl;
    std::cout << std::setfill('-') << std::setw(120) << "-" << std::setfill(' ') << std::endl;
    
    double max_relative_error = 0.0;
    const char* worst_case = NULL;
    
    for (int i = 0; i < 6; ++i)
    {
        const char* value_str = test_values[i];
        char* endptr;
        
        double double_value = std::strtod(value_str, &endptr);
        float float_value = std::strtof(value_str, &endptr);
        
        // 元の文字列から小数点以下部分を抽出
        const char* dot_pos = std::strchr(value_str, '.');
        double original_decimal = 0.0;
        if (dot_pos != NULL)
        {
            original_decimal = std::strtod(dot_pos, NULL);
        }
        
        // スケーリング（10^15倍）
        long long original_scaled = static_cast<long long>(original_decimal * 1e15);
        
        long long int_double = static_cast<long long>(double_value);
        double dec_double = double_value - static_cast<double>(int_double);
        long long double_scaled = static_cast<long long>(dec_double * 1e15);
        
        long long int_float = static_cast<long long>(static_cast<double>(float_value));
        double dec_float = static_cast<double>(float_value) - static_cast<double>(int_float);
        long long float_scaled = static_cast<long long>(dec_float * 1e15);
        
        long long float_error = float_scaled - original_scaled;
        double float_error_scaled = static_cast<double>(float_error) / 1e15;
        
        // 相対誤差を計算
        double relative_error = (double_value != 0.0) 
            ? std::abs(float_error_scaled) / std::abs(double_value) : 0.0;
        
        if (relative_error > max_relative_error)
        {
            max_relative_error = relative_error;
            worst_case = value_str;
        }
        
        std::cout << std::left << std::setw(15) << value_str
                  << std::right << std::setw(30) << double_value
                  << std::setw(30) << static_cast<double>(float_value)
                  << std::setw(25) << float_error_scaled
                  << std::setw(25) << relative_error << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "=== 結論 ===" << std::endl;
    std::cout << "最大相対誤差: " << max_relative_error << " (" << (max_relative_error * 100) << "%)" << std::endl;
    std::cout << "最悪ケース: " << worst_case << std::endl;
    std::cout << std::endl;
    
    // 実際の使用ケースでの影響
    std::cout << "=== 実際の使用ケースでの影響 ===" << std::endl;
    std::cout << "例: 1000 BTC * exchange_rate の場合" << std::endl;
    
    // 最大誤差ケースで計算
    if (worst_case)
    {
        char* endptr;
        double rate = std::strtod(worst_case, &endptr);
        float rate_float = std::strtof(worst_case, &endptr);
        
        double amount = 1000.0;
        double result_double = amount * rate;
        double result_float = amount * static_cast<double>(rate_float);
        double diff = std::abs(result_float - result_double);
        
        std::cout << "Exchange rate: " << worst_case << std::endl;
        std::cout << "Amount: 1000 BTC" << std::endl;
        std::cout << "Result (double): " << result_double << std::endl;
        std::cout << "Result (float):  " << result_float << std::endl;
        std::cout << "Difference:      " << diff << std::endl;
        std::cout << "Relative diff:   " << (diff / result_double * 100) << "%" << std::endl;
    }
    
    return 0;
}
