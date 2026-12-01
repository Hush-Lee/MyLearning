// 理解 mutable Lambda：用 Lambda 保存优化器的历史状态。
//
// 动量（momentum）更新公式：
//     V = beta * V + gradient
// 其中 V 在多次调用之间必须保持，因此 Lambda 需要按值捕获 V 并声明 mutable。
#include <algorithm> // std::for_each, std::transform
#include <iostream>
#include <vector>

using vector = std::vector<double>;

int main()
{
    // [V = vector()] 在 Lambda 内部保存一份自己的 V；mutable 允许修改它。
    auto momentum_optimizer = [V = vector()](const vector& gradient) mutable
    {
        if (V.empty())
        {
            V.resize(gradient.size(), 0.);
        }

        std::transform(V.begin(), V.end(), gradient.begin(), V.begin(),
            [](double v, double dx)
            {
                const double beta = 0.7;
                return v = beta * v + dx;
            });

        return V;
    };

    auto print = [](double d) { std::cout << d << " "; };

    const vector current_grads{1., 0., 1., 1., 0., 1.};

    for (int i = 0; i < 3; ++i)
    {
        const vector weight_update = momentum_optimizer(current_grads);
        std::for_each(weight_update.begin(), weight_update.end(), print);
        std::cout << "\n";
    }

    return 0;
}
