// 生成随机数：正态分布、均匀分布，以及用中心极限定理验证随机数生成器。
//
// 默认使用固定种子，保证每次运行结果一致；也可以通过命令行传入种子：
//     ./ch02_random_numbers 42
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <string_view>

namespace
{
constexpr int kSamples = 10'000;

// 采样并绘制 ASCII 直方图，同时输出样本均值与标准差。
template <typename Sampler>
void draw_histogram(std::string_view title, Sampler&& sample, std::mt19937& generator)
{
    std::map<int, int> histogram;

    double sum = 0.;
    double sum_of_squares = 0.;

    for (int n = 0; n < kSamples; ++n)
    {
        const double value = sample(generator);
        sum += value;
        sum_of_squares += value * value;
        histogram[static_cast<int>(std::lround(value))]++;
    }

    const double mean = sum / kSamples;
    const double variance = sum_of_squares / kSamples - mean * mean;
    const double stddev = std::sqrt(variance);

    std::cout << "\n" << title << "\n";
    std::cout << "mean = " << std::fixed << std::setprecision(3) << mean
              << ", stddev = " << stddev << "\n";

    for (const auto& [value, count] : histogram)
    {
        std::cout << std::setw(4) << value << ' '
                  << std::string(static_cast<std::size_t>(count) / 50, '*') << '\n';
    }
}
} // namespace

int main(int argc, char** argv)
{
    // 固定种子 => 可复现；传入参数 => 每次不同。
    const unsigned int seed =
        (argc > 1) ? static_cast<unsigned int>(std::stoul(argv[1])) : 1234u;

    std::cout << "seed = " << seed << "\n";

    std::mt19937 generator{seed};

    // 1) 正态分布 N(2, 3^2)，应该呈现钟形。
    std::normal_distribution<> normal{2., 3.};
    draw_histogram("normal distribution N(mean=2, stddev=3)",
        [&normal](std::mt19937& gen) { return normal(gen); }, generator);

    // 2) 均匀分布 U(-10, 13)，应该呈现矩形。
    std::uniform_real_distribution<> uniform{-10., 13.};
    draw_histogram("uniform distribution U(-10, 13)",
        [&uniform](std::mt19937& gen) { return uniform(gen); }, generator);

    // 3) 中心极限定理：多个均匀分布之和趋近于正态分布。
    std::uniform_real_distribution<> d1{-10., 13.};
    std::uniform_real_distribution<> d2{-5., 8.};
    std::uniform_real_distribution<> d3{3., 9.};
    std::uniform_real_distribution<> d4{-8., -1.};
    std::uniform_real_distribution<> d5{-10., 10.};

    draw_histogram("sum of five uniform distributions / 5 (CLT)",
        [&](std::mt19937& gen)
        {
            double value = d1(gen);
            value += d2(gen);
            value += d3(gen);
            value += d4(gen);
            value += d5(gen);
            return value / 5.;
        },
        generator);

    return 0;
}
