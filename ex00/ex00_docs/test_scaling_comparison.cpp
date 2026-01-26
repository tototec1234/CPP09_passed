#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <climits>
#include <cmath>

int main()
{
    const char* value_str = "66063.56";
    double double_value = std::strtod(value_str, NULL);
    float float_value = std::strtof(value_str, NULL);
    
    // 元の小数点以下部分
    const char* dot_pos = std::strchr(value_str, '.');
    double original_decimal = (dot_pos != NULL) ? std::strtod(dot_pos, NULL) : 0.0;
    
    // double値の小数点以下
    double decimal_double = double_value - static_cast<long long>(double_value);
    
    // float値の小数点以下
    double decimal_float = static_cast<double>(float_value) - static_cast<long long>(static_cast<double>(float_value));
    
    std::cout << std::fixed << std::setprecision(20);
    std::cout << "=== スケーリング係数の比較: 10^15 vs 10^17 ===" << std::endl;
    std::cout << "\nInput: " << value_str << std::endl;
    std::cout << "Original decimal: " << original_decimal << std::endl;
    std::cout << "double decimal:   " << decimal_double << std::endl;
    std::cout << "float decimal:    " << decimal_float << std::endl;
    
    std::cout << "\n=== 10^15倍の場合 ===" << std::endl;
    long long orig_15 = static_cast<long long>(original_decimal * 1e15);
    long long dbl_15 = static_cast<long long>(decimal_double * 1e15);
    long long flt_15 = static_cast<long long>(decimal_float * 1e15);
    long long err_dbl_15 = dbl_15 - orig_15;
    long long err_flt_15 = flt_15 - orig_15;
    
    std::cout << "Original * 10^15: " << orig_15 << std::endl;
    std::cout << "double * 10^15:   " << dbl_15 << " (error: " << err_dbl_15 << ")" << std::endl;
    std::cout << "float * 10^15:    " << flt_15 << " (error: " << err_flt_15 << ")" << std::endl;
    std::cout << "double error scaled: " << static_cast<double>(err_dbl_15) / 1e15 << std::endl;
    std::cout << "float error scaled:  " << static_cast<double>(err_flt_15) / 1e15 << std::endl;
    
    std::cout << "\n=== 10^17倍の場合 ===" << std::endl;
    // 10^17は大きすぎる可能性があるので、doubleで計算してからlong longに変換
    double orig_17_d = original_decimal * 1e17;
    double dbl_17_d = decimal_double * 1e17;
    double flt_17_d = decimal_float * 1e17;
    
    std::cout << "Original * 10^17 (double): " << orig_17_d << std::endl;
    std::cout << "double * 10^17 (double):   " << dbl_17_d << std::endl;
    std::cout << "float * 10^17 (double):    " << flt_17_d << std::endl;
    
    // long longに変換（オーバーフローの可能性をチェック）
    if (orig_17_d > LLONG_MAX || orig_17_d < LLONG_MIN) {
        std::cout << "WARNING: 10^17倍はlong longの範囲を超える可能性あり" << std::endl;
    } else {
        long long orig_17 = static_cast<long long>(orig_17_d);
        long long dbl_17 = static_cast<long long>(dbl_17_d);
        long long flt_17 = static_cast<long long>(flt_17_d);
        long long err_dbl_17 = dbl_17 - orig_17;
        long long err_flt_17 = flt_17 - orig_17;
        
        std::cout << "Original * 10^17 (long long): " << orig_17 << std::endl;
        std::cout << "double * 10^17 (long long):   " << dbl_17 << " (error: " << err_dbl_17 << ")" << std::endl;
        std::cout << "float * 10^17 (long long):    " << flt_17 << " (error: " << err_flt_17 << ")" << std::endl;
        std::cout << "double error scaled: " << static_cast<double>(err_dbl_17) / 1e17 << std::endl;
        std::cout << "float error scaled:  " << static_cast<double>(err_flt_17) / 1e17 << std::endl;
    }
    
    std::cout << "\n=== 比較 ===" << std::endl;
    std::cout << "10^15: double誤差を整数値として正確に表現可能" << std::endl;
    std::cout << "10^17: doubleの精度限界に近く、丸め誤差の影響が大きくなる可能性" << std::endl;
    std::cout << "結論: 10^15が実用的で安全な選択" << std::endl;
    
    return 0;
}
