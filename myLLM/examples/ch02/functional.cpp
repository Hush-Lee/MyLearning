// 使用函数式编程：std::function、函数对象与 Lambda。
//
// 原文示例遗漏了 <vector>，这里补上以保证可以独立编译。
#include <algorithm> // std::for_each
#include <functional> // std::function, std::less, std::less_equal, ...
#include <iostream>
#include <vector>

int main()
{
    std::vector<std::function<bool(double, double)>> comparators{
        std::less<double>(),
        std::less_equal<double>(),
        std::greater<double>(),
        std::greater_equal<double>()
    };

    double x = 10.;
    double y = 10.;

    // compare 是一个 Lambda：它捕获 x、y，并调用传入的比较器。
    auto compare = [&x, &y](const std::function<bool(double, double)>& comparator)
    {
        const bool result = comparator(x, y);
        std::cout << (result ? "TRUE" : "FALSE") << "\n";
    };

    std::for_each(comparators.begin(), comparators.end(), compare);

    return 0;
}
