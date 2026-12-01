// 练习 3：使用 Lambda 找出任意整数向量中第 k 小的数字。
//
// 这里用 std::nth_element：平均 O(n)，并且不需要完整排序。
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

int main()
{
    // 第 k 小的 k 从 1 开始计数。
    auto kth_smallest = [](std::vector<int> values, std::size_t k) -> int
    {
        if (k == 0 || k > values.size())
        {
            throw std::out_of_range("k must be in [1, values.size()]");
        }

        const auto position = values.begin() + static_cast<std::ptrdiff_t>(k - 1);
        std::nth_element(values.begin(), position, values.end());
        return *position;
    };

    const std::vector<int> values{7, 2, 9, 4, 1, 8, 3, 6, 5};

    std::cout << "values:";
    for (const int value : values)
    {
        std::cout << ' ' << value;
    }
    std::cout << "\n";

    for (std::size_t k = 1; k <= values.size(); ++k)
    {
        std::cout << "k = " << k << " -> " << kth_smallest(values, k) << "\n";
    }

    return 0;
}
