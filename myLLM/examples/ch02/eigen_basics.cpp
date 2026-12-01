// C++ 中的矩阵运算：矩阵乘积、逐元素运算、转置、逆、行列式。
#include <Eigen/Dense>
#include <iostream>

int main(int, char**)
{
    // A 是 2x2 方阵，后面用来演示逆矩阵与行列式。
    Eigen::MatrixXd A(2, 2);
    A(0, 0) = 2.;
    A(1, 0) = -2.;
    A(0, 1) = 3.;
    A(1, 1) = 1.;

    // B 是 2x3 矩阵，与 A 的列数（2）兼容，因此可以相乘。
    Eigen::MatrixXd B(2, 3);
    B(0, 0) = 1.;
    B(1, 0) = 1.;
    B(0, 1) = 2.;
    B(1, 1) = 2.;
    B(0, 2) = -1.;
    B(1, 2) = 1.;

    // 矩阵乘积（mulmat）：(2x2) * (2x3) -> (2x3)。
    const auto C = A * B;

    std::cout << "A:\n" << A << std::endl;
    std::cout << "B:\n" << B << std::endl;
    std::cout << "C = A * B:\n" << C << std::endl;

    // 按系数逐元素乘法：两个矩阵的尺寸必须完全一致。
    const auto D = B.cwiseProduct(C);
    std::cout << "coefficient-wise multiplication B .* C:\n" << D << std::endl;

    std::cout << "transpose of B:\n" << B.transpose() << std::endl;
    std::cout << "inverse of A:\n" << A.inverse() << std::endl;
    std::cout << "determinant of A: " << A.determinant() << std::endl;

    // 一元逐元素运算：对 A 的每个元素求平方。
    auto func_X_X = [](double x) { return x * x; };
    std::cout << "unaryExpr (x -> x*x) on A:\n" << A.unaryExpr(func_X_X) << std::endl;

    // 二元逐元素运算：B 与 C 对应元素相乘（结果与 cwiseProduct 相同）。
    auto func_X_Y = [](double x, double y) { return x * y; };
    std::cout << "binaryExpr (B, C, x*y):\n" << B.binaryExpr(C, func_X_Y) << std::endl;

    // 第 2 章“深度学习中的向量化”示例：
    // 把 3 个输入样本堆叠成一个矩阵，用一次矩阵乘法代替 3 次内积。
    Eigen::MatrixXd X(3, 2); // 3 个样本，每个样本 2 个特征
    X << 1., 2.,
         2., 1.,
         3., 0.5;

    Eigen::VectorXd W(2); // 权重
    W << 0.5, -0.5;

    std::cout << "batched output X * W:\n" << X * W << std::endl;

    return 0;
}
