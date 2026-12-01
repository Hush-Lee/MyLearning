// 向量化：对比“逐样本计算”和“堆叠成批量后做一次矩阵乘法”。
//
// 第 2 章的经验法则：
//   - 循环边界在进入循环前已知；
//   - 循环体不要引用上一次迭代的状态（如 A[i] = A[i-1] + B[i]）；
//   - 循环体保持简单、直线型代码；
//   - 优先使用 <algorithm>/<numeric> 与 Eigen，它们更容易被编译器向量化。
//
// 本目标在 CMake 中额外开启了 -O3 -march=native，便于观察 SIMD 效果。
#include <Eigen/Dense>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

namespace
{
using Clock = std::chrono::steady_clock;

template <typename Function>
double time_seconds(Function&& function, int repetitions)
{
    const auto start = Clock::now();
    volatile double sink = 0.;
    for (int i = 0; i < repetitions; ++i)
    {
        sink = sink + function();
    }
    const auto stop = Clock::now();
    return std::chrono::duration<double>(stop - start).count();
}
} // namespace

int main()
{
    constexpr std::size_t kBatch = 2048;   // 样本数
    constexpr std::size_t kFeatures = 1024; // 每个样本的特征数
    constexpr int kRepetitions = 20;

    std::mt19937 generator{1234u};
    std::uniform_real_distribution<double> distribution{-1., 1.};

    Eigen::MatrixXd X(kBatch, kFeatures);
    Eigen::VectorXd w(kFeatures);

    for (std::size_t i = 0; i < kBatch; ++i)
    {
        for (std::size_t j = 0; j < kFeatures; ++j)
        {
            X(i, j) = distribution(generator);
        }
    }
    for (std::size_t j = 0; j < kFeatures; ++j)
    {
        w(j) = distribution(generator);
    }

    // 方式一：用循环逐个样本做内积。
    auto per_sample = [&]()
    {
        double checksum = 0.;
        for (std::size_t i = 0; i < kBatch; ++i)
        {
            double value = 0.;
            for (std::size_t j = 0; j < kFeatures; ++j)
            {
                value += X(i, j) * w(j);
            }
            checksum += value;
        }
        return checksum;
    };

    // 方式二：把样本堆叠成矩阵，用一次矩阵乘法完成批量计算。
    auto batched = [&]()
    {
        const Eigen::VectorXd output = X * w;
        return output.sum();
    };

    // 预热，让缓存与频率进入稳定状态。
    const double warmup = per_sample() + batched();
    std::cout << "warmup checksum: " << warmup << "\n";

    const double per_sample_seconds = time_seconds(per_sample, kRepetitions);
    const double batched_seconds = time_seconds(batched, kRepetitions);

    const double operations = 2.0 * kBatch * kFeatures * kRepetitions;
    const auto throughput = [operations](double seconds)
    {
        return operations / seconds / 1e9; // GFLOP/s
    };

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "per-sample loop : " << per_sample_seconds * 1000. / kRepetitions
              << " ms/iter, " << throughput(per_sample_seconds) << " GFLOP/s\n";
    std::cout << "batched X * w   : " << batched_seconds * 1000. / kRepetitions
              << " ms/iter, " << throughput(batched_seconds) << " GFLOP/s\n";

    const double speedup = per_sample_seconds / batched_seconds;
    std::cout << "speedup (batched vs. per-sample): " << speedup << "x\n";

    return 0;
}
