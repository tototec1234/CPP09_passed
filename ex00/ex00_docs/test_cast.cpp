#include <iostream>
#include <iomanip>

int main()
{
    float f = 66063.5625f;
    double d = static_cast<double>(f);
    
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "float directly: " << f << std::endl;
    std::cout << "cast to double: " << d << std::endl;
    std::cout << "Are they same? " << (f == d ? "Yes" : "No") << std::endl;
    
    return 0;
}
