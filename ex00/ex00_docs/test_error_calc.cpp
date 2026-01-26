#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cmath>

int main()
{
    const char* value_str = "66063.56";
    char* endptr;
    
    double double_value = std::strtod(value_str, &endptr);
    float float_value = std::strtof(value_str, &endptr);
    
    // 元の文字列から小数点以下部分を抽出
    const char* dot_pos = std::strchr(value_str, '.');
    double original_decimal_part = 0.0;
    if (dot_pos != NULL)
    {
        original_decimal_part = std::strtod(dot_pos, NULL);
    }
    long long original_decimal_scaled = static_cast<long long>(original_decimal_part * 1e15);
    
    // double値の小数点以下
    long long integer_part_double = static_cast<long long>(double_value);
    double decimal_part_double = double_value - static_cast<double>(integer_part_double);
    long long double_decimal_scaled = static_cast<long long>(decimal_part_double * 1e15);
    long long double_error = double_decimal_scaled - original_decimal_scaled;
    double double_error_scaled = static_cast<double>(double_error) / 1e15;
    
    // float値の小数点以下
    long long integer_part_float = static_cast<long long>(static_cast<double>(float_value));
    double decimal_part_float = static_cast<double>(float_value) - static_cast<double>(integer_part_float);
    long long float_decimal_scaled = static_cast<long long>(decimal_part_float * 1e15);
    long long float_error = float_decimal_scaled - original_decimal_scaled;
    double float_error_scaled = static_cast<double>(float_error) / 1e15;
    
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "Input: " << value_str << std::endl;
    std::cout << "Original decimal part: 0.56" << std::endl;
    std::cout << "Original decimal * 10^15: " << original_decimal_scaled << std::endl;
    std::cout << std::endl;
    
    std::cout << "double value: " << double_value << std::endl;
    std::cout << "double decimal part: " << decimal_part_double << std::endl;
    std::cout << "double decimal * 10^15: " << double_decimal_scaled << std::endl;
    std::cout << "double error: " << double_error << std::endl;
    std::cout << "double error scaled: " << double_error_scaled << std::endl;
    std::cout << std::endl;
    
    std::cout << "float value: " << static_cast<double>(float_value) << std::endl;
    std::cout << "float decimal part: " << decimal_part_float << std::endl;
    std::cout << "float decimal * 10^15: " << float_decimal_scaled << std::endl;
    std::cout << "float error: " << float_error << std::endl;
    std::cout << "float error scaled: " << float_error_scaled << std::endl;
    std::cout << std::endl;
    
    std::cout << "=== 結論 ===" << std::endl;
    std::cout << "doubleの誤差: " << std::abs(double_error_scaled) << std::endl;
    std::cout << "floatの誤差: " << std::abs(float_error_scaled) << std::endl;
    std::cout << "誤差の比: float/double = " << std::abs(float_error_scaled / double_error_scaled) << "倍" << std::endl;
    
    return 0;
}
