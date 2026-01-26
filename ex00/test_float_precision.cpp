#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cmath>

int main()
{
    // テストケース: 66063.56をstrtofで変換
    float f = std::strtof("66063.56", NULL);
    double d = std::strtod("66063.56", NULL);
    
    std::cout << "=== floatの実際の値を表示する方法 ===\n\n";
    
    // 方法1: setprecision(9) - floatの正確な表示に必要な桁数
    std::cout << "1. setprecision(9): " << std::fixed << std::setprecision(9) << f << std::endl;
    
    // 方法2: setprecision(15) - より多くの桁数（floatの精度を超える）
    std::cout << "2. setprecision(15): " << std::setprecision(15) << f << std::endl;
    
    // 方法3: printf %.9g - 科学的記法と通常記法の自動選択
    std::cout << "3. printf %.9g: ";
    std::printf("%.9g\n", f);
    
    // 方法4: printf %.9e - 科学的記法
    std::cout << "4. printf %.9e: ";
    std::printf("%.9e\n", f);
    
    // 方法5: printf %.15f - 多くの桁数
    std::cout << "5. printf %.15f: ";
    std::printf("%.15f\n", f);
    
    std::cout << "\n=== 比較: double値 ===\n";
    std::cout << "double (setprecision 15): " << std::setprecision(15) << d << std::endl;
    std::printf("double (printf %.15f): %.15f\n", d);
    
    std::cout << "\n=== 差の確認 ===\n";
    double diff = std::abs(static_cast<double>(f) - d);
    std::cout << "Difference: " << std::scientific << diff << std::endl;
    
    return 0;
}
