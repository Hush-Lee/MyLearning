// 练习 2：使用 Eigen 将矩阵顺时针或逆时针旋转 90 度。
//
// 顺时针：先转置，再把每一行左右翻转。
// 逆时针：先转置，再把每一列上下翻转。
#include <Eigen/Dense>
#include <iostream>

int main()
{
    Eigen::MatrixXi A(3, 4);
    A << 1,  2,  3,  4,
         5,  6,  7,  8,
         9, 10, 11, 12;

    std::cout << "A:\n" << A << "\n\n";
    std::cout << "rotate 90 degrees clockwise:\n"
              << A.transpose().rowwise().reverse() << "\n\n";
    std::cout << "rotate 90 degrees counter-clockwise:\n"
              << A.transpose().colwise().reverse() << "\n";

    return 0;
}
