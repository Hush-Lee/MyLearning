// 练习 1：使用 Eigen 将矩阵垂直或水平翻转。
//
// Eigen 的 reverse() 返回一个表达式：
//   - rowwise().reverse()：对每一行做左右翻转（水平翻转）；
//   - colwise().reverse()：对每一列做上下翻转（垂直翻转）。
#include <Eigen/Dense>
#include <iostream>

int main()
{
    Eigen::MatrixXi A(3, 4);
    A << 1,  2,  3,  4,
         5,  6,  7,  8,
         9, 10, 11, 12;

    std::cout << "A:\n" << A << "\n\n";
    std::cout << "horizontal flip (left/right):\n"
              << A.rowwise().reverse() << "\n\n";
    std::cout << "vertical flip (up/down):\n"
              << A.colwise().reverse() << "\n\n";
    std::cout << "both flips:\n"
              << A.reverse() << "\n";

    return 0;
}
