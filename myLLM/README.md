# myLLM

跟随《深度学习：Modern C++ 中文版》逐章实现的 C++ 深度学习学习项目。

当前完成的是**第 2 章：用 Modern C++ 编写深度学习代码**的项目框架。
依赖统一由 [vcpkg](https://vcpkg.io/) 的 **manifest 模式**管理，构建系统使用 CMake + Ninja。

## 目录结构

```text
myLLM/
├── CMakeLists.txt          # 顶层构建脚本
├── CMakePresets.json       # Release / Debug 预设
├── vcpkg.json              # vcpkg manifest：声明 eigen3 依赖
├── .gitignore
├── examples/
│   └── ch02/               # 第 2 章示例
│       ├── hello_world.cpp
│       ├── functional.cpp
│       ├── mutable_lambda.cpp
│       ├── eigen_basics.cpp
│       ├── random_numbers.cpp
│       ├── vectorization.cpp
│       └── exercises/
│           ├── ex1_flip.cpp
│           ├── ex2_rotate.cpp
│           └── ex3_kth_smallest.cpp
└── README.md
```

构建产物统一位于 `build/`，可执行文件输出到 `build/bin/`。

## 环境要求

- CMake ≥ 3.21
- 支持 C++17 的编译器（GCC / Clang / MSVC）
- Ninja
- [vcpkg](https://github.com/microsoft/vcpkg)

本机已安装 vcpkg 时，只需让 `VCPKG_ROOT` 指向 vcpkg 仓库根目录：

```bash
export VCPKG_ROOT="$HOME/Documents/Tools/vcpkg"
```

如果还没有 vcpkg：

```bash
git clone https://github.com/microsoft/vcpkg.git "$HOME/Documents/Tools/vcpkg"
"$HOME/Documents/Tools/vcpkg/bootstrap-vcpkg.sh"
export VCPKG_ROOT="$HOME/Documents/Tools/vcpkg"
```

建议把 `export VCPKG_ROOT=...` 写入 `~/.zshrc` 或 `~/.bashrc`。

## 构建

```bash
cd myLLM

# 配置：vcpkg 会自动读取 vcpkg.json 并安装 Eigen
cmake --preset default

# 编译
cmake --build --preset default
```

首次配置时 vcpkg 会下载并编译 `eigen3`（Eigen 是纯头文件库，安装很快）。
依赖会装在 `build/vcpkg_installed/` 中，不会污染系统目录。

Debug 构建：

```bash
cmake --preset debug
cmake --build --preset debug
```

如果不使用 CMake Presets，也可以手动配置：

```bash
cmake -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build
```

## 运行示例

```bash
./build/bin/ch02_hello_world
./build/bin/ch02_functional
./build/bin/ch02_mutable_lambda
./build/bin/ch02_eigen_basics
./build/bin/ch02_random_numbers          # 固定种子 1234
./build/bin/ch02_random_numbers 42       # 指定种子
./build/bin/ch02_vectorization
```

练习：

```bash
./build/bin/ch02_ex1_flip
./build/bin/ch02_ex2_rotate
./build/bin/ch02_ex3_kth_smallest
```

## 第 2 章内容对照

| 书中主题 | 对应文件 | 要点 |
| --- | --- | --- |
| 编写并编译 C++ 程序 | `hello_world.cpp` | CMake 构建、独立构建目录 |
| 使用函数式编程 | `functional.cpp` | Lambda、`std::function`、`std::for_each` |
| 理解 mutable Lambda | `mutable_lambda.cpp` | 按值捕获 + `mutable` 保存优化器状态 |
| C++ 中的矩阵运算 | `eigen_basics.cpp` | 矩阵乘法、逐元素运算、转置/逆/行列式、批量输入 |
| 生成随机数 | `random_numbers.cpp` | `<random>`、固定种子、中心极限定理 |
| 向量化 | `vectorization.cpp` | 逐样本计算 vs. 批量矩阵乘法、`-O3 -march=native` |
| 练习 1 | `exercises/ex1_flip.cpp` | 水平/垂直翻转矩阵 |
| 练习 2 | `exercises/ex2_rotate.cpp` | 矩阵旋转 90° |
| 练习 3 | `exercises/ex3_kth_smallest.cpp` | Lambda + `std::nth_element` |

## 关于依赖管理

项目使用 vcpkg manifest 模式，依赖声明在 `vcpkg.json` 中：

```json
{
  "dependencies": ["eigen3"],
  "builtin-baseline": "..."
}
```

`builtin-baseline` 固定了依赖版本对应的 vcpkg 提交，保证不同机器上安装到一致的版本。
新增依赖时只需修改 `vcpkg.json` 并重新执行 `cmake --preset default`。

## 后续扩展

后续章节可以按同样的方式组织：

```text
examples/ch03/...        # 测试深度学习代码（GoogleTest、Boost）
examples/ch04/...        # 实现卷积
include/myllm/...        # 逐步沉淀可复用的层与算法
src/...
tests/...                # 第 3 章引入测试框架后启用
```

新增示例时，在 `CMakeLists.txt` 中调用：

```cmake
myllm_add_example(ch03_some_example
  examples/ch03/some_example.cpp
)
```

`myllm_add_example` 会自动链接 Eigen 与全书的警告选项，并把可执行文件放到 `build/bin/`。
