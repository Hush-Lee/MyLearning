# 关于作者

**Luiz Carlos d'Oleron** 是一名人工智能工程师，就职于 Improvess。凭借在基于 Java/JEE/C++ 技术的软件架构与开发方面的扎实基础，Luiz 在人工智能的实际应用方面积累了丰富的经验。他的专攻领域尤其聚焦于统计机器学习，包括数据挖掘技术，以及贝叶斯网络（Bayesian networks）与基于智能体（agent-based）的系统。


# 前言

**第 1 章：深度学习编程入门**——本章为理解深度学习及其在 C++ 中的应用打下基础。它概述了使用深度学习的好处、开发者在没有坚实基础时所面临的挑战，以及核心的神经网络架构。你将了解深度学习如何解决复杂问题，以及本书将要涵盖的具体领域。

**第 2 章：用现代 C++ 编写深度学习代码**——要构建高效的深度学习模型，精通现代 C++ 是必不可少的。本章回顾了关键的 C++ 特性，并介绍了诸如 Eigen 等重要库，通过实际示例展示它们如何在深度学习实现中被运用。

**第 3 章：测试深度学习代码**——稳健的深度学习模型需要彻底的测试，尤其是考虑到它们固有的随机性。本章介绍了测试机器学习代码的技术，重点在于控制随机性并运用统计检验来确保可靠性。

**第 4 章：实现卷积**——本章深入讲解**卷积神经网络**（**CNN**），这是现代深度学习的基石。你将学习实现二维卷积，理解填充（padding）与步幅（stride），并在一个实际的图像特征提取实验中应用这些概念。

**第 5 章：编写全连接层**——理解全连接层对于构建完整的神经网络至关重要。本章涵盖其实现方式、局限性以及实际应用，包括将二维数据展平（flatten）以作为线性输入。

**第 6 章：通过最小化代价函数进行学习**——高效的模型训练依赖于最小化代价函数。本章介绍了用于回归与分类的多种代价函数，并演示如何运用它们来优化模型性能。

**第 7 章：定义激活函数**——激活函数为神经网络引入非线性，使其能够学习复杂的模式。本章涵盖 sigmoid、ReLU、softmax 等核心激活函数及其实际实现。

**第 8 章：使用池化层**——池化层对于降低维度和提取关键特征至关重要。本章探讨了最大池化（MaxPooling）与平均池化（AveragePooling），并阐释它们在构建高效深度学习模型中的作用。

**第 9 章：编写梯度下降算法**——梯度下降算法是模型优化的基础。本章详细讲解其实现，包括梯度计算与停止条件，并以卷积核训练作为实际示例。

**第 10 章：编写反向传播算法**——反向传播使得深度神经网络的高效训练成为可能。本章解释其实现，并以 MNIST 数据集进行手写数字识别为例演示其用法。

**第 11 章：欠拟合、过拟合与正则化**——通过实现交叉验证、小批量（mini-batching）以及使用性能评价指标来改进你的训练流程。本章阐释训练循环以及如何正确地评估你的模型。

**第 12 章：实现交叉验证、小批量与模型性能评价指标**——要达到最佳的模型性能，需要解决欠拟合与过拟合问题。本章介绍了用于提升泛化能力（generalization）的正则化技术。

**第 13 章：实现优化器**——SGD、Momentum、RMSProp、Adam 等高级优化器能够提升训练效率。本章详细讲解它们的实现及其在深度学习中的应用。

**第 14 章：引入计算机视觉模型**——本章介绍计算机视觉领域及其在深度学习中的应用。你将了解数据增强（data augmentation），以及如何在你的数据集与模型中实现它。

**第 15 章：开发图像分类器**——本章提供一份使用 CIFAR 数据集构建图像分类器的实践指南，涵盖模型定义、训练与评估。

**第 16 章：借助迁移学习提升训练性能**——本章将讲解迁移学习与模型冻结（model freezing）。你将学习如何利用预训练网络，并大幅加快学习过程。

**第 17 章：开发目标定位系统**——最后一章演示了目标定位系统的实现，将所学概念应用于一个真实的计算机视觉任务，并使用 IoU（交并比）来评估模型性能。


# 第 1 章　深度学习编程导论

## 引言

作为工程师，每当遇到新问题，我们首先想到的其中一个问题就是：应该用哪种技术来解决它？在过去的 15 年里，深度学习一直是这个问题更常见的答案。

涉及物理仿真、医疗诊断、欺诈检测、艺术生成、自动驾驶、监控、娱乐、自动化投资、分子动力学、文本翻译、机器人值守系统，以及无穷无尽的应用清单的项目，都证明了深度学习算法在执行高复杂度任务时能够达到人类（有时甚至超越人类）的水平。

## 本章结构

本章是概念性较强的一章，涵盖以下定义：

- 理解深度学习
- 理解全连接层
- 全连接层的局限性
- 卷积神经网络
- 循环神经网络
- 生成对抗网络
- 强化学习

## 学习目标

在本书中，我们将从实现驱动的视角介绍最重要的一些深度学习算法的相关细节。

尽管我们会以通俗的方式描述这些算法，但我们会使用 C++ 作为编程语言来演示它们的实现。具体而言，我们将使用现代 C++ 特性，这些特性为实现模型提供了一种流畅、简洁、快速且可靠的方式。

除了算法本身，我们还会探讨实际工程中的实现问题，例如向量化和 GPU 编程。

由于深度学习也像其他任何代码一样编写，它在部署到生产环境之前必须经过测试。因此，我们将从软件工程的角度介绍如何测试深度学习代码，同时考虑其固有的随机性以及关于可复现性的问题。

## 理解深度学习

深度学习是机器学习的一个分支，而机器学习（ML）又是人工智能（AI）的一个分支。事实上，深度学习中涉及的大多数概念在该技术出现之前多年就已经为人所知。优化、误差传播、欠拟合 / 过拟合以及神经网络，在深度学习研究者开始考虑卷积层之前就已经为人所知。在大多数情况下，谈论深度学习与谈论机器学习一样简单或复杂。下图展示了这三者之间的关系：

![](images/Figure_1.1.png)

**图 1.1：人工智能、机器学习与深度学习之间的关系**

那么，是什么让深度学习比机器学习更特别或更值得关注呢？为了回答这个问题，让我们先了解一下深度学习出现之前模型是如何工作的。

## 理解全连接层

请看下面这个经典多层神经网络的示意：

![](images/Figure_1.2.png)

**图 1.2：包含全连接层的 4 层神经网络**

多年来，这类模型是唯一可用的神经网络架构类型。在这类网络中，每个神经元都与下一层的所有神经元完全连接。这就是为什么这类层被称为全连接层。在全连接层中，每个连接都由一个数（float 类型）表示，这个数字也称为权重或突触（synapsis）。

我们如何在全连接层中进行计算？这是一个简单的过程。每个神经元的值是前一层神经元值与其对应权重的线性组合。例如，神经元 N0 的值：

![](images/Figure_1.3.png)

**图 1.3：神经元 N0 的求值**

N0 的值由下式给出：

![](images/Figure_1.4.png)

**图 1.4：求取神经元 N0 的值**

我们可以计算出第一个隐藏层中每个神经元的值，如下图所示：

![](images/Figure_1.5.png)

**图 1.5：求取其余神经元的值**

将这些等式化简为一个矩阵运算，我们得到：

![](images/Figure_1.6.png)

**图 1.6：求取第一个隐藏层神经元值的矩阵公式**

或者，简写如下：

![](images/Figure_1.7.png)

**图 1.7：第一个隐藏层矩阵公式的简记表示**

其中，N 是表示第一个隐藏层神经元的向量，I 是包含输入值的向量，W01 是连接输入层与第一个隐藏层的权重矩阵。同理，我们可以得到：

![](images/Figure_1.8.png)

**图 1.8：求取第二个隐藏层的值**

其中 M 是第二个隐藏层，而：

![](images/Figure_1.9.png)

**图 1.9：求取输出值**

其中 O 是输出层：

![](images/Figure_1.10.png)

**图 1.10：完整的前向计算**

看待神经网络的另一种方式是将其视为函数复合：

![](images/Figure_1.11.png)

**图 1.11：将神经网络建模为函数复合**

在这种视角下，每一层都被视为一个函数，它使用前一层的输出值作为输入来产生某种计算。事实上，这正是神经网络的正式定义，对于证明神经网络相关定理和数学性质的应用数学家而言更有用。

除了神经元和权重之外，神经网络还有其他需要提及的要素，例如激活函数和偏置。我们将在第 5、6、7 章介绍它们以及神经网络的其他相关主题。暂时，让我们先来理解为什么这种经典模型在复杂的真实场景上表现不佳。

## 全连接层的局限性

几十年来，带全连接层的多层网络是唯一可用的神经网络模型。然而，从早期开始，人们就很清楚这种模型存在严重的实际局限性。理解全连接层的主要问题并不算难。让我们重新审视前面的例子：

![](images/Figure_1.12.png)

**图 1.12：前一个网络在第一个隐藏层包含 6 个神经元**

如果你试着数一数，会发现这个模型有 16 个神经元和 56 个连接。现在，让我们把每一层的神经元数量翻倍：

![](images/Figure_1.13.png)

**图 1.13：神经元数量翻倍的新的网络**

我们现在有 32 个神经元，但连接数达到了 224，是之前模型的四倍。

值得注意的是，仅仅将神经元数量翻倍，连接数就急剧增加。如果我们使用包含 1000 或 4000 个神经元的层，全连接层将产生拥有数百万个系数的巨大权重矩阵。处理如此巨大的权重矩阵是个实实在在的问题，因为即使计算机拥有足够大的内存来存放这些数据，执行矩阵乘法也会非常缓慢，无法用于实时应用。

> **注：** 全连接层在内存和算力方面的代价都极其高昂。

总之，由于连接数的爆炸式增长，仅使用全连接层且神经元数量众多的传统神经网络往往慢得惊人，在真实场景中大多不实用。因此，原始的神经网络往往是浅层网络，通常（最多）只包含四个内部层。

除了这种可扩展性问题之外，全连接层还有另一个关键缺陷：它们对平移、缩放或旋转不具备不变性。这意味着，例如，如果你训练一个网络来识别苹果图像，苹果在训练数据中的位置就会产生重要影响。无论它们偏右、居中还是偏左，也无论苹果离相机远还是近，所有这些因素都会严重影响模型在不同位置、角度和尺寸下检测苹果的能力：

![](images/Figure_1.14.png)

**图 1.14：平移与姿态变化**

这种不变性问题困扰了机器学习界多年，因为全连接模型——当时几乎是唯一可用的神经网络模型——在物体姿态与训练数据中的姿态不同时，泛化能力很差。

幸运的是，深度学习所发展出的方法帮助我们克服了这些局限，使我们能够设计包含数十甚至数百层的网络，即所谓的深度模型。但是，深度学习研究者是如何构建出如此深的模型的呢？答案就是使用卷积层，如下文所述。

## 卷积神经网络

卷积神经网络 [1]（convolutional neural network，简称 CNN）是深度学习带来的第一项引人注目的改进。顾名思义，CNN 使用卷积层。卷积层使用卷积，这是一种特殊的矩阵运算：

![](images/Figure_1.15.png)

**图 1.15：卷积示例**

上面的例子展示了一个 4×4 输入矩阵被一个 3×3 卷积核卷积的过程。该运算得到一个 2×2 的输出矩阵。注意，卷积核在输入矩阵上滑动，使得这种运算更适合处理类网格的输入（例如图像）。

我们将在第 4 章“实现卷积”中详细介绍卷积。目前，我们可以通过上面的例子简要描述这一运算。

在这个卷积中，2×2 输出矩阵的计算方式如下：

1. 将第一个 3×3 切片中的每个系数与对应的卷积核系数相乘并求和：*3×1 + 2×0 + 4×(-1) + 2×2 + 5×0 + 0×(-2) + 1×1 + 3×0 + 6×(-1) = -2*，将结果值存入输出矩阵的位置 (0,0)。
2. 将第二个 3×3 切片中的每个系数与卷积核系数相乘：*2×1 + 4×0 + 1×(-1) + 5×2 + 0×0 + 5×(-2) + 3×1 + 6×0 + 2×(-1) = 2*，将结果存入输出矩阵的位置 (0,1)。
3. 对第三个切片重复该乘积运算：*2×1 + 5×0 + 0×(-1) + 1×2 + 3×0 + 6×(-2) + 1×1 + 2×0 + 3×(-1) = -10*，将结果存入输出矩阵的位置 (1,0)。
4. 最后，计算最后一个切片与卷积核的乘积：*5×1 + 0×0 + 5×(-1) + 3×2 + 6×0 + 2×(-2) + 2×1 + 3×0 + 7×(-1) = -3*，将该值赋给输出矩阵的位置 (1,1)。

卷积之所以重要，是因为它们解决了神经网络的若干重要问题：

- 与全连接权重矩阵相比，卷积核非常小，大幅降低了每层的时间和内存代价。因此，我们可以在神经元数量和层数上构建更大的模型。
- 由于卷积核在输入数据上滑动，不存在像全连接层中那样固定的连接。因此，即使存在平移、旋转或缩放方面的变化，卷积核也更容易捕捉数据中的规律。换句话说，由于一种称为参数共享 [2]（parameter sharing）的现象，卷积神经网络比全连接模型对变化更具鲁棒性。

卷积神经网络对机器学习领域产生了重大影响，尤其是在计算机视觉任务方面。在 CNN 出现之后，使用神经网络处理常规尺寸的图像才首次在世界范围内变得可行且实用。图像分类器、目标检测器、人脸识别系统以及许多其他复杂应用，最终都以 CNN 为核心得以开发出来。

在此背景下，AlexNet [3] 是最早引人注目的卷积网络之一，在 2012 年的 ImageNet 大规模视觉识别挑战赛（ILSVRC）[4] 中获胜。AlexNet 的架构如下所示：

![](images/Figure_1.16.png)

**图 1.16：AlexNet 架构**

如果不计入输入层和输出层，AlexNet 有十一个内部层，这使它成为深度学习模型的一个名副其实的例子。这十一个隐藏层中有五个是卷积层，三个是最大池化层。最后三个隐藏层是全连接层。事实上，我们会在其他几种 CNN 架构中发现同样的结构模式：在网络开头是一系列由最大池化层交错的卷积层，随后是尾部一小组全连接层。在类似这样的网络中，包含卷积层和最大池化层的前半部分通常称为特征提取器（feature extractor），而最后一组全连接层通常称为头部（head）或顶端（top）。参见下图：

![](images/Figure_1.17.png)

**图 1.17：通用 CNN 架构**

> **注：** 最大池化层将在第 8 章“使用池化层”中介绍。

将网络划分为特征提取器和头部，为我们提供了复用预训练模型来解决新问题的机会，这种技术传统上称为迁移学习（transfer learning）。迁移学习以及其他高级技术将在本书最后部分讨论。

下表 [5] 总结了 AlexNet 的架构：

| Layer | Tensor size | Weights | Bias | Parameters |
|---|---|---|---|---|
| Input Image | 227x227x3 | 0 | 0 | 0 |
| Conv-1 | 55x55x96 | 34,848 | 96 | 34,944 |
| MaxPool-1 | 27x27x96 | 0 | 0 | 0 |
| Conv-2 | 27x27x256 | 614,400 | 256 | 614,656 |
| MaxPool-2 | 13x13x256 | 0 | 0 | 0 |
| Conv-3 | 13x13x384 | 884,736 | 384 | 885,120 |
| Conv-4 | 13x13x384 | 1,327,104 | 384 | 1,327,488 |
| Conv-5 | 13x13x256 | 884,736 | 256 | 884,992 |
| MaxPool-3 | 6x6x256 | 0 |  | 0 |
| FC-1 | 4096×1 | 37,748,736 | 4,096 | 37,752,832 |
| FC-2 | 4096×1 | 16,777,216 | 4,096 | 16,781,312 |
| FC-3 | 1000×1 | 4,096,000 | 1000 | 4,097,000 |
| Output | 1000×1 | 0 | 0 | 0 |
| Total |  |  |  | 62,378,344 |

**表 1.1：指标**

注意，绝大多数参数都存储在全连接层中，这显著影响了该网络的总体训练代价。

AlexNet 的最后一层使用了一种称为 softmax 的特殊激活函数。softmax 激活的一个重要方面是，它的输出模拟离散随机分布。简单来说，AlexNet 的输出可以看作是对 1000 个可能类别中每一个的概率。这些值中的绝大多数接近零，但预测类别就是输出值最大的那个。

下图展示了 softmax 激活在 AlexNet 中是如何工作的：

![](images/Figure_1.18.png)

**图 1.18：AlexNet 中的 softmax 输出**

在这个例子中，softmax 给“暹罗猫（Siamese Cat）”类别打出了最大值。所有其他 999 个类别都被打上一个较小的正值。由于 softmax 输出表现得像离散随机分布，所有分数的总和始终为 100%。

> **注：** softmax 以及其他相关激活函数将在第 7 章“定义激活函数”中讨论。

除了 AlexNet，人们还提出了许多其他不同的网络架构，它们始终以卷积为核心组件。下表 [6] 总结了其中一些最流行的架构：

| Model | Size (MB) | Top-1 Accuracy | Top-5 Accuracy | Parameters | Depth |
|---|---|---|---|---|---|
| VGG16 | 528 | 71.3% | 90.1% | 138.4M | 16 |
| VGG19 | 549 | 71.3% | 90.0% | 143.7M | 19 |
| ResNet50 | 98 | 74.9% | 92.1% | 25.6M | 107 |
| InceptionV3 | 92 | 77.9% | 93.7% | 23.9M | 189 |
| MobileNet | 16 | 70.4% | 89.5% | 4.3M | 55 |
| EfficientNetB0 | 29 | 77.1% | 93.3% | 5.3M | 132 |
| EfficientNetB1 | 31 | 79.1% | 94.4% | 7.9M | 186 |
| EfficientNetB2 | 36 | 80.1% | 94.9% | 9.2M | 186 |
| EfficientNetB3 | 48 | 81.6% | 95.7% | 12.3M | 210 |
| EfficientNetB4 | 75 | 82.9% | 96.4% | 19.5M | 258 |
| EfficientNetB5 | 118 | 83.6% | 96.7% | 30.6M | 312 |
| EfficientNetB6 | 166 | 84.0% | 96.8% | 43.3M | 360 |
| EfficientNetB7 | 256 | 84.3% | 97.0% | 66.7M | 438 |

**表 1.2：流行的 CNN 架构**

卷积网络的设计与训练中有若干重要细节，例如池化层、激活函数、步幅、填充等。这些方面将在本书中陆续讨论。

## 循环神经网络

卷积神经网络显著提升了模型对类网格数据（如图像）进行推理的性能。然而，一种被称为序列数据的不同类型数据，即便对新型模型而言也一直是个难题。

序列数据通常出现在涉及自然语言处理的应用领域中。请看以下例子：

- 给定一段用语言 X 写成的文本，将其自动翻译成另一种语言 Y。
- 给定一段某人的语音片段，将其中的信息以文本形式转录出来。
- 给定一段文本，判定其中的信息含义。

情感分析（sentimental analysis）是提取文本含义的一个著名例子 [7]。将电影评论的情感分类为正面、负面或中性这一问题，曾是深度学习早期阶段提出的几种序列模型的流行基准。

然而，为什么传统模型或 CNN 模型对这类数据无效呢？我们来看两条虚构的评论：

| Review | Sentiment |
|---|---|
| This movie is awesome. | Positive |
| Personally, I did not like the movie that much. | Negative |

**表 1.3：虚构的评论示例**

这里的第一个问题是，这类数据原本不是数值型的。要将输入与权重矩阵相乘，它们必须是数值型的。因此，第一个问题是：如何将文本数据编码为数值表示？为了简单起见，我们使用一个字典：

| Word | Index |
|---|---|
| a | 0 |
| ... | ... |
| awesome | 104 |
| ... | ... |
| be | 408 |
| ... | ... |
| didn’t | 1504 |
| ... | ... |
| i | 4001 |
| ... | ... |
| is | 4805 |
| it | 4806 |
| ... | ... |
| like | 7028 |
| ... | ... |
| movie | 8123 |
| ... | ... |
| much | 9148 |
| ... | ... |
| personally | 9576 |
| ... | ... |
| That | 9601 |
| ... | ... |
| The | 9699 |
| ... | ... |
| This | 9875 |
| ... | ... |
| Zulu | 9999 |

**表 1.4：字典示例**

该字典是一个索引，其中的单词按字典序升序排列。现在，我们可以对句子进行编码：

| Sentence | Representation |
|---|---|
| This movie is awesome. | 9875 8123 4805 104 |
| Personally, I did not like the movie that much. | 9576 4001 1504 7028 9699 8123 9601 9148 |

**表 1.5：编码示例**

这里的主要挑战显而易见：两种表示的长度不同。任何使用固定长度输入的尝试，都会被迫截断序列（导致信息丢失），或者使用巨大的填充输入来容纳任意长度的句子（同样代价高昂且问题重重）。循环神经网络（RNN）的出现正是为了解决这个问题。

最常见的循环神经网络类型由一个循环定义：相同的结构被输入中的每个词元（token）依次多次喂入 [1]。

![](images/Figure_1.19.png)

**图 1.19：循环神经网络的表示**

在我们的情感分析问题中，无论序列是短是长，我们都可以用单词列表来喂入网络。最终的输出是最后一次迭代后的网络输出。这种行为如下所示：

![](images/Figure_1.20.png)

**图 1.20：在 RNN 上执行推理**

这种特定的 RNN 架构解决了两个重要问题：

- 输入具有不同的长度。
- 每个单词都依赖于它前面的单词。

然而，这种网络无法捕捉一个单词与它后续单词之间的关系。人们提出了各种 RNN 架构设计，以解决这种双向依赖以及序列数据中存在的其他相关问题。

## 生成对抗网络

本章到目前为止讨论的网络都属于判别模型（discriminative models）的例子。在判别模型中，网络利用来自特征空间的输入数据执行分类或回归任务。如今，另一种常见用法是生成模型（generative models）。在生成模型中，网络输出特征空间中逼真的样本。我们在下表中看一些判别任务和生成任务的例子：

| Discriminative models | Generative models |
|---|---|
| Given an image, detect whether there is a cat or a dog. | Given an input X = cat or X = dog generate a realistic image of a cat or a dog. |
| Given a clip of speech, extract the message. | Given a text, generate a realistic audio clip of someone reciting the given text. |
| Find human faces in an image. | Generate realistic images of human faces. |
| Identify if a movie review is positive or negative. | Generate a positive or negative movie review. |
| Given a text within a question, extract what the text is asking. | Given a question, generate an answer. |

**表 1.6：判别模型与生成模型的比较**

生成模型如今大受追捧，在知识产权、伦理和就业前景方面引发了诸多争议。你可以在这个网站上看到一些逼真假脸的例子：**https://www.thispersondoesnotexist.com/**。

从工程角度来看，创建生成模型有多种方法。生成对抗网络（GAN）[2] 是当今最成功的网络之一。一个生成对抗网络（GAN）模型由两个部分构成：判别器（discriminator）和生成器（generator）。

为了便于理解，假设我们要构建一个 GAN 来生成逼真的假猫图像。在这样的 GAN 中，生成器是生成假图像的模型，而判别器是判断图像是真还是假的模型。参见下图：

![](images/Figure_1.21.png)

**图 1.21：判别器推断图像是假的还是真实的**

我们为什么需要判别器？判别器在生成器的训练过程中使用。在训练之前，生成器还无法生成逼真的猫图像。同样，在训练之前，判别器也不知道如何判断图像是真还是假。在训练过程中，判别器将学习如何把图像分类为假或真，而生成器将学习如何生成逼真的假图像。为此，训练会使用真实的猫图像。

![](images/Figure_1.22.png)

**图 1.22：用猫图像训练生成对抗网络**

因此，GAN 的训练构成了一个博弈：生成器试图通过生成逼真的输出来欺骗判别器，而判别器则试图学习如何检测图像是假还是真。如果训练良好，最终生成器能够生成高度逼真的输出，从而骗过判别器。在这个阶段，我们可以丢弃判别器，并使用生成器来输出逼真的假图像。你可以在这里看到一些逼真的假猫图像的例子：**http://thesecatsdonotexist.com/**

## 强化学习

在机器学习中，系统通常被建模为以下三类之一：监督学习（supervised learning）、无监督学习（unsupervised learning）和强化学习（reinforcement learning）。这些类别描述如下：

- 监督学习：学习过程在于发现一个函数的近似，该函数将一组输入 X 映射到对应的输出 Y。[8]
- 无监督学习：学习过程在于发现数据中潜在的模式与规律，且无需明确的反馈。
- 强化学习：学习过程涉及通过与环境的互动来创造训练数据。模型从互动之后的反馈中学习。[9]

在强化学习中，我们不使用“模型”一词，而是使用“智能体（agent）”一词，意指一个对其周围环境执行动作的实际主体。这些动作产生的反馈，从智能体的视角来看，可以视为对正面、负面或中性响应信号的一种数值表示。在类似这样的系统中，模型（即智能体）从“选择要执行的动作、执行这些动作、获取并理解反馈”这一过程中学习，这种反馈被称为奖励信号（reward signal）。

从根本上说，强化学习智能体的主要目标是最大化全局奖励信号。由于智能体只有在执行动作之后才知道奖励信号，它会选择能使奖励估计最大化的动作。然而，有若干方面使得这一决策过程本质上非常困难，例如：

- 非平稳环境
- 延迟奖励
- 感知噪声
- 执行器噪声
- 感知的多样性
- 不可观测性

此时，深度学习开始在强化学习系统中发挥作用。

深度学习在强化学习系统中最常见的应用是执行动作选择，这通常被称为深度强化学习（deep reinforcement learning）[10]。深度学习与强化学习结合最成功的方法之一，是使用 CNN 来定义 Q 函数（Q-functions）：这些函数用于估计在给定状态下采取动作的奖励，在某些任务（如玩电子游戏）上已经超越人类表现。参见下图：

![](images/Figure_1.23.png)

**图 1.23：用深度强化学习玩一款老电子游戏 [9]**

关于应用于强化学习和无监督学习的深度学习的更详细讨论，超出了本书的范围。因此，后续章节将专门介绍应用于监督学习问题的深度学习。

## 本章小结

本章向读者介绍了深度学习的概念。我们讨论了深度学习的起源、该领域的重要进展，以及最先进的架构设计与范式。

在下一章中，我们将探讨使用现代 C++ 作为编程语言来实现深度学习算法的各个方面。

## 练习

1. 举出监督学习、无监督学习和强化学习系统的现实世界例子。
2. 编写一个函数 `std::vector<std::vector<double>> product(const std::vector<std::vector<double>> &A, const std::vector<std::vector<double>> &B)`，用于计算 A 与 B 的矩阵乘积。在本练习中，假定 A 和 B 始终是矩形的二维向量。参考 [11] 了解如何计算矩阵乘法。
3. 编写一个函数 `std::vector<std::vector<double>> convolution(const std::vector<std::vector<double>> &A, const std::vector<std::vector<double>> &K)`，用于计算 A 被卷积核 K 卷积的矩阵卷积。在本练习中，假定 A 始终是矩形的二维向量，而 K 始终是 3×3 矩阵。
4. 改写 `product(...)` 和 `convolution(...)`，使其返回内部执行的代数乘法和加法的总数。比较这两个函数的计算代价。

## 参考文献

[1] Aggarwal, Neural Networks and Deep Learning, Chapter 8, Convolutional Neural Network, Springer, 2018.

[2] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[3] Krizhevsky, Sutskever & Hinton: ImageNet Classification with Deep Convolutional Neural Networks.

[4] ImageNet Large Scale Visual Recognition Challenge (ILSVRC) 2012, URL: **https://www.image-net.org/challenges/LSVRC/2012/index.php**

[5] Satya Mallick and Sunita Nayak, Number of Parameters and Tensor Sizes in a Convolutional Neural Network (CNN), available at https://learnopencv.com/number-of-parameters-and-tensor-sizes-in-convolutional-neural-network/

[6] Keras applications, URL: **https://keras.io/api/applications**

[7] Maas et al., Learning Word Vectors for Sentiment Analysis, 2011.

[8] Russell & Norvig, Artificial Intelligence, a Modern Approach, Prentice Hall, 2010.

[9] Richard Sutton and Andrew G. Barto, Reinforcement Learning: An Introduction, MIT Press, 2018.

[10] Volodymyr Mnih et al., Playing Atari with Deep Reinforcement Learning.

[11] Matrix multiplication, available at: **https://www.ucl.ac.uk/~ucahmto/0005_2021/Ch3.S2.html**


# 第 2 章　用 Modern C++ 编写深度学习代码

## 引言

本章介绍一些与编写深度学习模型相关的 C++ 特性和 API。此外，本章还介绍了 Eigen —— 一个用于实现这些算法所需的线性代数与矩阵运算的开源 C++ 库。最后，本章讨论 C++ 程序中的向量化。

## 本章结构

以下是本章的总体路线图：

- 编写并编译 C++ 程序
- 构建 C++ 项目
- 编写现代 C++ 程序
- 使用函数式编程
- C++ 中的矩阵运算
- 生成随机数
- 向量化

## 学习目标

本章将教会你如何使用函数式编程等现代特性来编写 C++ 程序。你还将了解如何使用 Eigen API 执行矩阵计算，并理解编写可向量化代码的准则。

## 编写并编译 C++ 程序

让我们从一个非常简单的 C++ 示例 hello_world.cpp 开始：

```
#include <iostream>

int main(int, char**)
{
std::cout << "Hello World\n";
return 0;
}
```

要运行这个程序，需要先使用 C++ 编译器对它进行编译。C++ 编译器有若干种选择，其中 GNU 编译器集合（GNU Compiler Collection，简称 GCC [1]）是当今最流行的编译器之一。

假设上面的代码已保存为 `hello_world.cpp` 文件，我们可以用 GCC 通过以下命令来编译它：

```
g++ hello_world.cpp -o my_program
```

这条命令会生成一个名为 my_program 的可执行文件，可按如下方式运行：

```
./my_program
```

在 Linux 上运行该程序的效果如下图所示：

![](images/Figure_2.1.png)

**图 2.1：在 Linux 上编译并运行 Hello World 程序**

GCC 可用于 Linux 和 Windows 系统。在 Linux 机器上如何安装 GCC，取决于具体的 Linux 发行版。在 Windows 上，你可以通过 MSYS2 [2] 使用 Mingw-w64 来安装 GCC。在 Windows 上运行该程序的效果如下图所示：

![](images/Figure_2.2.png)

**图 2.2：在 Windows 上编译并运行 Hello World 程序**

具体选择哪一款 C++ 编译器或操作系统纯属个人偏好。你可以使用任何你喜欢的符合 C++17 [3] 标准的编译器来运行本书中的示例。可查看以下链接获取 C++17 编译器列表：**https://en.cppreference.com/w/cpp/compiler_support/17**

## 构建 C++ 项目

构建真实的现代程序需要编译多个源文件、第三方库以及辅助资源。在实践中，构建自动化工具能让事情变得更轻松、更整洁。具体而言，我们使用 CMake [4] —— 最流行的 C++ 构建工具，并将其与 GNU Make [5] 结合使用。

使用 CMake 与 Make 构建项目非常简单。请看下面这个 CMakeLists.txt 文件：

```
cmake_minimum_required(VERSION 3.8)

set(PROJECT_NAME hello_world)
project(${PROJECT_NAME} CXX)

# 默认使用 Release 构建类型
if(NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# C++17 是必须的
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_DIR}/hello_world.cpp)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)

# 定义输出文件夹
set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "bin")
```

我们可以用这个文件来构建我们的简单示例，方式如下：

![](images/Figure_2.3.png)

**图 2.3：在 Linux 上使用 cmake 与 make 构建项目**

我们也可以在 Windows 上使用 CMake 与 Make：

![](images/Figure_2.4.png)

**图 2.4：在 Windows 上使用 cmake 与 make 构建项目**

一个良好的做法是把项目构建在与源文件所在文件夹不同的目录中。我们只需这样做即可：

```
mkdir build
cd build
cmake..
```

事实证明，在不同的文件夹中构建项目，便于清理构建产物，而不会有误删源文件或项目资源的风险。

## 编写现代 C++ 程序

自 C++11 [6] 标准以来，C++ 语言引入了若干重要特性，旨在以更快、更可靠的方式开发更复杂的程序。这些特性被非正式地称为现代 C++（modern C++）。在本书中，我们将大量使用其中部分特性，尤其是：

- 函数式特性
- `<algorithm>`、`<functional>` 与 `<numeric>` 头文件
- 统计头文件

## 使用函数式编程

C++ 是一种多范式编程语言，支持多种编程范式。这意味着它可以用不同的风格来创建程序，包括面向对象编程（OOP）、过程式编程以及函数式编程。请看下面这个示例：

```
#include <algorithm> // std::for_each：遍历容器
#include <functional> // std::less、std::less_equal、std::greater、std::greater_equal：比较函数对象
#include <iostream> // std::cout：标准输出

int main()
{

std::vector<std::function<bool(double, double)>> comparators
{
std::less<double>(),
std::less_equal<double>(),
std::greater<double>(),
std::greater_equal<double>()
};

double x = 10.;
double y = 10.;
auto compare = [&x, &y](const std::function<bool(double, double)> &comparator)
{
bool b = comparator(x, y);
std::cout << (b?"TRUE": "FALSE") << "\n";
};

std::for_each(comparators.begin(), comparators.end(), compare);

return 0;
}
```

这个示例使用了一些我们想花时间来理解的特性。让我们从介绍 `<functional>` 头文件开始。`std::function`、`std::less`、`std::less_equal`、`std::greater` 与 `std::greater_equal` 都是在不使用指针的情况下执行多态调用的例子。

这段代码的一个关键点是 Lambda 的使用：

```
auto compare = [&x, &y](const std::function<bool(double, double)> &comparator)
{
bool b = comparator(x, y);
std::cout << (b?"TRUE": "FALSE") << "\n";
};
```

一个 Lambda 由三部分组成：

- 捕获列表。在本例中为 [&x, &y]。
- 参数列表（const std::function<bool(double, double)> &comparator）。
- 函数体（花括号 {...} 之间的语句）。

使用 Lambda 时需要记住的要点有：

- 参数列表与函数体子句的工作方式与任何普通函数相同。
- 捕获子句定义了哪些外部变量可以在 Lambda 函数体中被引用。
- 与普通函数不同，在 C++ 中，Lambda 没有名字。
- 由于 Lambda 本质上是对象，我们可以像对待任何其他对象一样把它们赋给变量。
- 在上一个例子中，compare 只是我们赋予该 Lambda 的变量名。

Lambda 极其有用。我们将在本书中大量使用它们，以便尽可能地简化示例。

### 理解 mutable Lambda

默认情况下，Lambda 是不可变对象，这意味着 Lambda 在任意一次调用之后都不会改变。通常，这种行为已经足够。例如，考虑下面这个 L2 正则化项：

```
auto L2 = [](const std::vector<double> &V)
{
double p = 0.01;
return std::inner_product(V.begin(), V.end(), V.begin(), 0.0) * p;
};
```

如果你还不知道什么是正则化项（regularizer），不必担心。我们将在*第 12 章，实现交叉验证、小批量与模型评价指标*中详细讨论。到目前为止，我们关心的只是理解如何使用 Lambda。这个 Lambda 计算向量 V 与自身的內积，并将结果乘以 0.01。无需对 V 或内存中的任何其他位置做任何改动。

现在，考虑另一个例子：

```
#include <algorithm>
#include <iostream>

using vector = std::vector<double>;

int main()
{

auto momentum_optimizer = [V = vector()](const vector &gradient) mutable
{
if (V.empty()) V.resize(gradient.size(), 0.);
std::transform(V.begin(), V.end(), gradient.begin(), V.begin(), [](double v, double dx)
{
double beta = 0.7;
return v = beta * v + dx;
});
return V;
};

auto print = [](double d) { std::cout << d << " "; };

const vector current_grads {1., 0., 1., 1., 0., 1.};
for (int i = 0; i < 3; ++i)
{
vector weight_update = momentum_optimizer(current_grads);
std::for_each(weight_update.begin(), weight_update.end(), print);
std::cout << "\n";
}

return 0;
}
```

这里的关键点是，该 Lambda 使用关键字 mutable 进行了定义：

```
auto momentum_optimizer = [V = vector()](const vector &gradient) mutable
{
//. . .
};
```

mutable Lambda 可以对任何按值捕获的变量执行写操作。在本例中，捕获列表中唯一的变量是向量 `V`。因此，每次调用该 Lambda 都会产生不同的输出：

![](images/Figure_2.5.png)

**图 2.5：使用 mutable 的副作用 Lambda**

在*第 13 章，实现优化器*中，我们将看到记忆化（memorization）是一种能让算法搜索速度更快的重要手段，例如通过实现优化器。mutable Lambda 让我们更容易地实现记忆化。

## C++ 中的矩阵运算

矩阵是一种网格状的数据结构，广泛用于机器学习、统计编程、图像处理、游戏以及科学计算。尽管使用广泛，C++ 本身并没有原生的矩阵数据结构实现。

正如我们将在后续章节中看到的，矩阵（以及它们的近亲张量）在深度学习算法中扮演着核心角色。虽然我们可以（尝试）使用 STL 容器（如 vector、list、deque 等）来模拟矩阵，但此处最佳方案是使用可靠的第三方矩阵实现。在本书中，我们将为此使用 Eigen [6]。

使用 Eigen 有若干优势。其中之一在于 Eigen 仅由头文件组成。因此，你无需在机器上构建或安装 Eigen。相反，你只需从它的 GitLab 仓库 **https://gitlab.com/libeigen/eigen** 下载 Eigen 并复制到某个文件夹即可。告诉编译器在哪里能找到头文件，就大功告成了。

尽管简单，但手动下载 Eigen 并不是最佳方案。你可以用 CMake 将这一过程自动化以节省时间，方式如下：

```
cmake_minimum_required(VERSION 3.8)

set(PROJECT_NAME eigen_premier)
project(${PROJECT_NAME} CXX)

# 默认使用 Release 构建类型
if(NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 下载并配置 Eigen
include(FetchContent)

FetchContent_Declare(
Eigen3
GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
GIT_TAG        6e4d5d4832a1736ba2f6faa7087b61227dba8e7b
)
FetchContent_MakeAvailable(Eigen3)

add_executable(${PROJECT_NAME} "${PROJECT_SOURCE_DIR}/src/main.cpp")

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
target_link_libraries(${PROJECT_NAME} Eigen3::Eigen)
```

然后你就可以像往常一样构建项目：

```
$ mkdir build
$ cd build
$ cmake..
$ make
```

这个简单的 Eigen 项目可以在本书的 GitHub 仓库中找到。我们使用的是 GIT_TAG 6e4d5d4832a1736ba2f6faa7087b61227dba8e7b，这是 Eigen 3.4.90 版本的一个近期提交。如果你想使用最新的库改进，可以将其改为 *master*。

如果你已经在机器上安装了 Eigen 并想使用它，你只需让 CMake 去查找该库即可：

```
cmake_minimum_required (VERSION 3.0)
project (eigen_premier)

find_package (Eigen3 3.4 REQUIRED NO_MODULE)

add_executable (${PROJECT_NAME} main.cpp)
target_link_libraries (${PROJECT_NAME}  Eigen3::Eigen)
```

根据你在该系统上安装 Eigen 的方式不同，CMake 可能找不到它。这种情况下，请查阅 Eigen 的在线文档以了解如何处理。

### 常见矩阵运算

一旦把 Eigen 加入头文件路径，我们就来学习如何用它在 C++ 中执行矩阵运算。最著名的矩阵运算是矩阵与矩阵的乘法，通常称为矩阵乘积（matrix product）或 mulmat：

```
#include <iostream>
#include <Eigen/Dense>

int main(int, char **)
{
Eigen::MatrixXd A(2, 2);
A(0, 0) = 2.;
A(1, 0) = -2.;
A(0, 1) = 3.;
A(1, 1) = 1.;

Eigen::MatrixXd B(2, 3);
B(0, 0) = 1.;
B(1, 0) = 1.;
B(0, 1) = 2.;
B(1, 1) = 2.;
B(0, 2) = -1.;
B(1, 2) = 1.;

auto C = A * B;

std::cout << "A:\n" << A << std::endl;
std::cout << "B:\n" << B << std::endl;
std::cout << "C:\n" << C << std::endl;

return 0;
}
```

注意我们包含了 Eigen 头文件：

```
#include <Eigen/Dense>
```

一旦执行，这段代码会输出：

![](images/Figure_2.6.png)

**图 2.6：使用 Eigen 进行矩阵乘法**

如果你熟悉矩阵乘法，大概知道这个运算仅对两个尺寸兼容的矩阵有定义。其限制在于，第一个矩阵的列数必须恰好等于第二个矩阵的行数。以下图为例来看一下：

![](images/Figure_2.7.png)

**图 2.7：矩阵乘法示例**

结果矩阵的行数与第一个矩阵相同，列数与第二个矩阵相同。

还存在另一种将两个矩阵相乘的方式。我们可以执行按系数逐元素的乘法，如下图所示：

```
auto D = B.cwiseProduct(C);
std::cout << "coefficient-wise multiplication of B & C is:\n" << D << std::endl;
```

在按系数逐元素乘法中，两个矩阵的列数或行数必须完全匹配：

![](images/Figure_2.8.png)

**图 2.8：按系数逐元素矩阵乘法**

注意 `B` 和 `C` 具有相同的列数与行数。除了按系数逐元素乘法，你还可以执行求和、相减、相除等其他多种算术运算。

### 计算矩阵的转置、逆与行列式

借助 Eigen，我们可以轻松求得方阵的行列式与逆矩阵：

```
std::cout << "The inverse of A is:\n" << A.inverse() << std::endl;
std::cout << "The determinant of A is:\n" << A.determinant() << std::endl;
```

同理，我们可以对任意矩阵求转置：

```
std::cout << "The transpose of B is:\n" << B.transpose() << std::endl;
```

### 一元与二元按系数逐元素运算

Eigen 让我们能够轻松执行任意一元或二元逐元素运算：

```
std::cout << "Example of unary operation:\n\n";
auto func_X_X = [](double x){return x * x;};
std::cout << A.unaryExpr(func_X_X) << std::endl;

std::cout << "\nExample of binary operation:\n\n»;
auto func_X_Y = [](double x, double y){return x * y;};
std::cout << B.binaryExpr(C, func_X_Y) << std::endl;
```

Eigen 提供了一份内置的按系数逐元素数学函数清单 [13]，可直接用于我们的程序。

## 生成随机数

某些深度学习算法具有内在的随机性。例如，我们经常使用随机生成的数字来初始化模型参数。另一个重要的例子是在训练期间，为了减弱记录顺序中任何偏置的影响，会对训练样本进行随机打乱。

C++11 引入了内置的随机数生成器，提供了一种更简便的方式来生成服从特定统计分布的随机数。这些特性位于 `<random>` 头文件中。让我们从一个绘制正态分布的示意性示例开始：

```
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <string>

std::random_device rd {};

int main(int, char**)
{
std::mt19937 random_generator {rd()};

std::normal_distribution<> distro {2, 3};

std::map<int, int> histogram;

for (int n = 0; n < 10’000; ++n) {
int val = std::round(distro(random_generator));
histogram[val]++;
}

for (auto [x, y] : histogram) {
std::cout << std::setw(2) << x << ' ' << std::string(y / 20, '*') << '\n';
}

return 0;
}
```

这段代码绘制了均值为 2、标准差为 3 的正态分布的粗略图形：

![](images/Figure_2.9.png)

**图 2.9：正态分布的钟形**

正如预期，正态分布图具有这种典型的钟形。如果我们把正态分布：

```
std::normal_distribution<> distro {2, 3};
```

替换为均匀分布：

```
std::uniform_real_distribution<> distro {-10, 13};
```

我们会得到类似下面的结果：

![](images/Figure_2.10.png)

**图 2.10：均匀分布的矩形形状**

与正态分布不同，均匀分布具有这种矩形形状，如上图所示。

我们可以使用中心极限定理（central limit theorem）[8] 来检验一切是否真的如预期般运作：

```
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <string>

std::random_device rd {};

int main(int, char**)
{
const unsigned int seed = rd();
std::mt19937 random_generator {seed};

std::uniform_real_distribution<> distro {-10, 13};
std::uniform_real_distribution<> distro2 {-5, 8};
std::uniform_real_distribution<> distro3 {3, 9};
std::uniform_real_distribution<> distro4 {-8, -1};
std::uniform_real_distribution<> distro5 {-10, 10};

std::map<int, int> histogram;

for (int n = 0; n < 10’000; ++n) {
double val = distro(random_generator);
val += distro2(random_generator);
val += distro3(random_generator);
val += distro4(random_generator);
val += distro5(random_generator);
val /= 5.;
histogram[std::round(val)]++;
}

for (auto [x, y] : histogram) {
std::cout << std::setw(2) << x << ' ' << std::string(y / 20, '*') << '\n';
}

std::cout << distro(random_generator) << "\n";

return 0;
}
```

这段代码如何帮我们检验随机包是否尽职尽责？根据 *Rényi* [9]：

*“……在非常一般的条件下，大量独立随机变量之和的分布会趋近于正态分布。”*

这一发现被称为中心极限定理（central limit theorem，CLT）。CLT 解释了为什么正态分布在现实场景、自然现象以及 ML 模型中也会如此频繁地出现。根据 CLT，任意种类随机变量之和都呈现正态分布的形状。这正是这段代码想要展示的：

![](images/Figure_2.11.png)

**图 2.11：多个均匀分布之和的钟形**

这个简单的实验表明，随机数包确实在做它该做的事，至少就中心极限趋势而言是如此。

由于（伪）内置的随机生成特性，每次运行这个程序时，结果都会略有不同。如果我们需要控制随机性以获得可复现的结果，该怎么办？这种情况下，我们可以静态地设置种子：

```
int main(int, char**)
{
const unsigned int seed = 1234;
std::mt19937 random_generator {seed};
...
}
```

现在，该程序每次执行都会输出相同的结果。

值得注意的是，`<random>` 头文件中提供的这些内置统计分布仅用于随机数生成。在下一章中，我们将介绍 Boost 统计包，在那里可以找到更完整的统计分布实现。

## 向量化

编写任何东西都有两个主要关切：

- 代码必须给出正确的输出
- 代码必须执行得足够快。

当然，这两个目标并非总能同时达成。在此我们将讨论向量化，这是一种现代方法，让我们能够充分利用 CPU 资源，在不影响算法输出质量的前提下实现更快的算法执行。

向量化是一个通用术语，指某些处理单元 [10][11] 以并行方式执行相互独立的算术运算、从而按执行单元的数量缩短总体计算时间的能力。

注意，向量化所提供的并行与线程提供的并行并非同一类型，后者中不同的代码序列以并发方式执行。

向量化的核心思想是以并行方式执行顺序的、相互独立的运算。考虑下面这个例子：

```
for (int i = 0; i < 1024; i++)
{
A[i] = A[i] + B[i];
}
```

支持向量化的编译器会把这段代码替换为类似下面的形式：

```
for(i=0; i < 512; i += 2)
{
A[i] = A[i] + B[i];
A[i + 1] = A[i + 1] + B[i + 1];
}
```

如果底层硬件（CPU）也支持向量化，循环内的两个运算将被并行执行，理论上将总体处理时间缩短为原来的二分之一。这之所以可行，是因为 CPU 具有重复的资源，例如重复的寄存器，它们像两个独立的执行单元一样工作。

> **注：** 实际上，把数据复制到并行寄存器中会有一些开销。因此，使用向量化时性能上的收益并不总是一条直线式的线性提升。

在具有四个执行单元的硬件上，循环会被展开如下：

```
for(i=0; i < 256; i += 4)
{
A[i] = A[i] + B[i];
A[i + 1] = A[i + 1] + B[i + 1];
A[i + 2] = A[i + 2] + B[i + 2];
A[i + 3] = A[i + 3] + B[i + 3];
}
```

这一组新指令会带来（接近）4 倍的执行加速。向量化之所以非常便利，首先是因为它在不影响程序输出的前提下提升了执行性能。其次，它由编译器、操作系统与硬件实现，无需程序员直接干预。因此，一般而言，原始源代码无需修改即可使用向量化。但程序员必须留意一些要点 [12]：

- 重要的是确保编译器支持向量化。某些编译器带有必须设置才能启用向量化的向量化标志。
- 循环边界必须在循环开始之前就已知，通常通过静态字面量、常量或不受循环体影响的变量来确定。
- 循环体内的指令不应引用先前的状态。执行诸如 A[i] = A[i — 1] + B[i] 这样的操作，若编译器无法安全地确定 A[i-1] 在当前指令调用时是否有效，就可能阻碍向量化。
- 循环体内的指令应当简单且为直线型代码。内联函数调用以及此前已被向量化的函数也允许使用。复杂的逻辑、子例程、嵌套循环以及一般意义上的函数调用，都会阻碍向量化生效。

遵循这些规则可能颇为棘手。要确定代码是否以向量化方式运行始终很难。一种替代方案是检查编译器生成的机器码，寻找特定的向量化指令。当然，这既耗时又绝非易事。

作为经验法则，使用 `<algorithm>`、`<functional>` 与 `<numeric>` 头文件中的例程，再加上 STL 容器，所写出的精简代码更可能被向量化。

### 深度学习中的向量化

在真实的深度学习项目中，向量化通过缩短总体训练时间或推理时间发挥着重要作用。例如，在训练期间，称为批量（batches）的训练数据集子集会以向量化的方式被处理。

本书示例中使用的线性代数库 Eigen 以向量化的方式执行其矩阵运算。正因如此，我们通常把行数据聚合成批量，以实现更快的运算执行。考虑下面这个例子：

![](images/Figure_2.12.png)

**图 2.12：向量化运算**

在这个例子中，与其用六个输入向量（X0、X1、X2、X3、X4 与 X5）各自执行六次独立的內积，我们更倾向于把它们堆叠起来组成一个矩阵。然后，我们可以运行一次 mulmat 乘法来得到相同的结果，却以更快的方式执行。

### Eigen 中的向量化

Eigen 拥有自己内置的向量化系统，只要编译器与底层硬件支持向量化，它默认就会启用。请查阅文档 [14] 以了解如何在 Eigen 中配置向量化的细节。

## 本章小结

在本章中，我们介绍了一些更相关的编程技术与 API，用以编写深度学习算法。我们讨论了现代 C++ 特性，尤其是函数式编程，它让我们能以友好的方式开发出更可靠、更快速的代码。本书示例中使用的 C++ 线性代数库 Eigen 也被做了介绍，并对其部分特性进行了简要讨论。我们以向量化收尾本章，列举了编写可向量化程序以实现更快执行的一些准则。

## 练习

1. 使用 Eigen 编写一个程序，将矩阵垂直或水平翻转。
2. 使用 Eigen 编写一个程序，将矩阵顺时针或逆时针旋转 90 度。
3. 使用 Lambda 编写一个函数，找出任意整数向量中第 k 小的数字。

## 参考文献

[1] GNU GCC, available at **https://gcc.gnu.org/**

[2] MSYS2, available at **https://www.msys2.org/**

[3] C++17, available at **https://en.cppreference.com/w/cpp/17**

[4] CMake, available at **https://cmake.org/**

[5] GNU Make, available at **https://www.gnu.org/software/make/**

[6] C++11, available at **https://en.cppreference.com/w/cpp/11**

[7] Eigen, available at **https://eigen.tuxfamily.org/**

[8] Yuval Filmus, Two Proofs of the Central Limit Theorem, available at **https://www.cs.toronto.edu/~yuvalf/CLT.pdf**

[9] A. Rényi, Probability Theory, Dover, 1970

[10] Intel Single Instruction Multiple Data, available at **https://www.intel.com/content/www/us/en/developer/articles/technical/simd-made-easy-with-intel-ispc.html**

[11] AMD Optimizing CPU Libraries, available at **https://www.amd.com/en/developer/aocl.html**

[12] Intel, Vectorization of Loops, available at **https://www.intel.com/content/www/us/en/developer/articles/technical/requirements-for-vectorizable-loops.html**

[13] Eigen coefficient-wise math functions, available at **https://eigen.tuxfamily.org/dox-3.3/group__CoeffwiseMathFunctions.html**

[14] Vectorization in Eigen, available at **https://eigen.tuxfamily.org/index.php?title=FAQ#Vectorization**


# 第 3 章　测试深度学习代码

## 引言

与任何通用代码一样，深度学习算法在投入生产环境部署之前必须经过测试。然而，有两个主要因素使得测试深度学习代码更为关键，即：高度的适应性，以及深度学习模型中普遍存在的随机性。在本章中，我们将理解这些因素，并学习如何使用 GoogleTest 框架与 Boost 统计库来为我们的模型构建可靠的测试套件。

## 本章结构

本章路线图如下：

- 测试深度学习代码的重要性
- 深度学习模型的随机性
- 初识 GoogleTest 框架
- 应对深度学习代码的随机性
- 理解假设检验
- 测试驱动开发

## 学习目标

学完本章后，你将理解如何使用 GoogleTest 框架与统计检验来测试你的深度学习代码。你还将从测试工程的角度，了解深度学习代码区别于其他传统代码的最重要的几个方面。

## 测试深度学习代码的重要性

正如文献 [1] 所指出的，调试深度学习模型并非易事。一般而言，在实现新算法时，很难判断性能不佳究竟是由于算法本身效率低下，还是由于实现上的错误。现在，让我们理解在评估深度学习代码正确性时面临的两个主要挑战来源。

### 深度学习组件的高适应性

开发深度学习模型时一个较为显著的挑战是，它们由多个往往高度自适应的小部件组成。结果是，如果某个组件因为存在 bug 而表现不佳，其他组件能够进行适应，使整个模型达到一种次优但并非灾难性的性能。

尽管这种适应性使模型更加鲁棒，但另一方面，对于我们这些算法开发者而言，寻找 bug 变成了一项具有挑战性的任务。用专业的术语来说，深度学习模型的高度适应性使其可测试性 [2] 变得更难。

针对这一问题，推荐的做法非常直白，并且对软件开发者而言绝非新鲜事物：我们将对每个独立的部分，或者使用更小的组合，进行单独测试。通过逐个测试模型的单元，我们就能在不被其他部分外部影响干扰的情况下，评估每一部分的正确性。这一方法将在本章后续部分展开。

## 深度学习模型的随机性

深度学习中的一个主要关注点是，找到一个合适的模型来完成指定的任务。这一搜索过程被称为模型训练。模型是通过一种称为训练算法的特殊流程来训练的。简而言之，训练算法执行一种算法搜索，大致类似于在一个多维空间上沿着不同的路径前行。在这一过程中，算法利用从数据中收集到的信息，来决定哪条路径更有希望走下去。

在初始阶段，训练算法尚未收集到任何信息。因此，无法先验地知道哪条路径更有希望或更无希望。为了迈出第一步，训练算法使用一种称为随机初始化的技术来决定走哪条路径。

随机初始化是深度学习模型中随机性的来源之一。事实上，随机性被广泛用作在搜索过程中探索不同路径的一种替代手段。

除了随机初始化之外，我们还可以列举：

- 训练开始前的记录打乱
- 每个轮次期间的记录打乱
- DropOut 中的随机节点丢弃

尽管随机性有助于应对搜索空间的空间复杂性，但它同时也为模型注入了随机性行为，使其输出值无法被先验地精确预测。这种非确定性行为使得获取可复现的输出并不容易。由于可复现性是测试 [2] 的一个关键方面，随机性便成为评估深度学习算法正确性的一个重要关注点。

因此，在评估算法的实现时，我们必须牢记，某些特性并不适合用传统方式来测试——在传统方式中，你有一个期望的精确值，用来与特性的实际输出进行核对。对于此类情况，我们将改用统计的方式来评估代码的正确性。本章将对此方法进行说明。

## 初识 GoogleTest 框架

在本章开头，我们谈到了测试模型各个独立组件的重要性，以降低高适应性对可测试性带来的负面影响。在软件工程中，我们使用单元测试来达到这一目的。GoogleTest 框架 [3] 是一个成熟且流行的引擎，用于为 C++ 代码创建单元测试。现在，我们将对它进行介绍。

我们可以参考 GoogleTest 文档，了解如何搭建我们的 `cmake` 构建：

```
cmake_minimum_required(VERSION 3.8)

set(PROJECT_NAME googletest_example)
project(${PROJECT_NAME} CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

option(BUILD_TESTS "Build the tests" OFF)

if(BUILD_TESTS)

# 使用 google test。参见 https://github.com/google/googletest/blob/main/docs/quickstart-cmake.md

include(FetchContent)
FetchContent_Declare(
googletest
URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

set(PROJECT_TEST_NAME test_${PROJECT_NAME})

file(GLOB_RECURSE TEST_SRC_FILES "${PROJECT_SOURCE_DIR}/tests/*.cpp" "${PROJECT_SOURCE_DIR}/src/*.cpp")
add_executable(${PROJECT_TEST_NAME} ${TEST_SRC_FILES})
target_compile_options(${PROJECT_TEST_NAME} PRIVATE -Wall -Wextra -pedantic -Wno-enum-compare -Wno-maybe-uninitialized -Wno-uninitialized -Wno-unused-parameter)
target_link_libraries(${PROJECT_TEST_NAME} GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(${PROJECT_TEST_NAME})

endif()
```

上面的这个 CMake 配置文件与我们曾在 *第 2 章，用现代 C++ 编写深度学习代码* 中使用过的 `CMakeList.txt` 文件非常相似。这里唯一的区别在于 `BUILD_TESTS` 这一段：

```
option(BUILD_TESTS "Build the tests" OFF)

if(BUILD_TESTS)
...
endif()
```

默认情况下，`BUILD_TESTS` 标志被设为 `OFF`。要启用测试，我们必须将 `BUILD_TESTS` 设为 `ON`。这可以在调用 `cmake` 时于运行时完成：

```
cmake -DBUILD_TESTS=ON..
```

随后 CMake 会下载 GoogleTest 并为我们的项目进行配置。现在，让我们为模型创建一些测试。

### 编写第一个单元测试

假设我们开发了如下函数：

```
float sigmoid(float z) {
float result;
if (z >= 45.f)
result = 1.f;
else if (z <= -45.f)
result = 0.f;
else
result = 1.f / (1.f + exp(-z));
return result;
}
```

这个函数就是机器学习中最知名的激活函数之一，称为 sigmoid 函数。我们将在 *第 7 章，定义激活函数* 中稍后介绍 sigmoid 及其他激活函数。暂时，我们仅将这个函数视为一个需要被测试的特性。

在编写第一个测试之前，让我们更好地理解待测特性。一个简洁的办法是观察该函数的曲线图：

![](images/Figure_3.1.png)

**图 3.1：sigmoid 函数曲线图**

通过分析这张曲线图，我们可以意识到，该函数在两个重要的极限处具有特定取值：当 z ⟶ + ∞ 时与当 z ⟶ - ∞ 时，分别趋近于 1 和 0。再次查看曲线图，我们还可以得出 `sigmoid(0) = 0.5`。我们将利用这些信息来编写第一个单元测试：

```
#include <gtest/gtest.h>

#include "my_functions.hpp"

TEST(SigmoidTest, BaseCases)
{
float actual = sigmoid(-100.);
float expected = 0;

EXPECT_NEAR(actual, expected, 1e-7f) << "Sigmoid lower bound test failed";

EXPECT_NEAR(sigmoid(100.), 1., 1e-7f) << "Sigmoid upper bound test failed";

EXPECT_NEAR(sigmoid(.0), .5, 1e-7f) << "Sigmoid center position test failed";
}
```

这是一个非常简单的测试。我们使用 `sigmoid(z)` 来计算 sigmoid 函数在值 z 处的取值，然后将这个实际输出与我们的理论值进行比对。我们使用 GoogleTest 宏 `EXPECT_NEAR` 来执行这一比对。`EXPECT_NEAR` 有三个参数：

- 实际值
- 期望值
- 用于比较浮点数的容差阈值

由于任何系统中都存在的浮点精度问题，我们绝不应该像在 `x == 0.3018705302f` 中那样直接使用相等运算符来比较浮点数。相反，我们应该使用某个容差区间，例如 `(x <= 0.3018705302f + epsilon) && (x >= 0.3018705302f – epsilon)`。这正是 `EXPECT_NEAR` 所做的事情，在最后一个示例中 `epsilon = 1e-7f`。

我们可以如下准备我们的测试项目：

![](images/Figure_3.2.png)

**图 3.2：在 Windows 上使用 CMake 生成项目 make 文件**

然后，调用 `make`：

![](images/Figure_3.3.png)

**图 3.3：使用 make 构建测试**

> **提示：** 在 Windows 系统上，我们应该按如下方式调用 CMake：

```
cmake -G "MinGW Makefiles" -DBUILD_TESTS=ON..
```

> **提示：** 在 Linux 机器上，我们只需按如下方式调用：

```
cmake -DBUILD_TESTS=ON..
without the -G "MinGW Makefiles" flag
```

项目构建完成后，我们终于可以运行它来查看结果：

![](images/Figure_3.4.png)

**图 3.4：运行测试**

测试已经通过，这是一件好事。我们可以将这一行：

```
float actual = sigmoid(-100.);
```

改为：

```
float actual = sigmoid(-10.);
```

再次运行 `make`：

![](images/Figure_3.5.png)

**图 3.5：两次构建测试**

现在，当我们运行测试时，它会导致一次失败：

![](images/Figure_3.6.png)

**图 3.6：测试失败**

> **注：** 在现实中，测试失败绝对不是坏事。它仅意味着编写测试的投入通过发现一个 bug 而得到了回报。真正的问题在于我们有代码却没有任何测试去检查它。

只要像 `EXPECT_NEAR` 或 `EXPECT_EQ` 这样的断言未被满足，测试失败就总会被抛出。我们将在后面进一步了解它们。

### 使用 EXPECT_EQ 与 EXPECT_THROW

考虑下面这个未经优化的函数，它旨在找出一个未排序数组的中间值：

```
int find_middle(const std::vector<int> & arr) {

const size_t N = arr.size();

if (N == 0) {
throw std::invalid_argument("cannot find the middle of an empty vector");
}

std::vector<int> copy = arr;

std::sort(copy.begin(), copy.end());

int result = copy[N/2];

return result;

}
```

这段代码主要执行两个操作：

- *第 9 行*，对数组做一个完整的副本，以及
- *第 11 行*，对副本数组进行排序。

的确，`find_middle()` 函数的实现方式使得这段代码不太适合生产环境。稍加努力，我们或许能想出一个更精简的替代方案。然而，优化这一实现并非我们当下的关注点。此时，我们只对按原样测试 `find_middle()` 感兴趣。让我们设想两个场景来测试这个函数。第一种情况是数组长度为奇数时：

![](images/Figure_3.7.png)

**图 3.7：获取奇数长度数组的中间值**

现在，让我们考虑数组长度为偶数的情况：

![](images/Figure_3.8.png)

**图 3.8：获取偶数长度数组的中间值**

如果数组长度为偶数，我们有两个可返回的选项，即排序后数组中心处的两个数字之一。我们的 `find_middle()` 实现使用了最右边那个。现在，是时候为这些场景写一些测试了：

```
TEST(OddCase, BaseCases)
{
std::vector<int> vec {9, 4, 1, 11, 20, -1, 2};
int actual = find_middle(vec);

EXPECT_EQ(4, actual);
}

TEST(EvenCase, BaseCases)
{
std::vector<int> vec {9, 4, 11, 20, -1, 2};
int actual = find_middle(vec);

EXPECT_EQ(9, actual);
}

TEST(CheckEmptyVector, BaseCases)
{

EXPECT_THROW({
std::vector<int> vec; // 一个空向量
find_middle(vec);
}, std::invalid_argument);

}
```

这个示例与前一个测试 sigmoid 函数的示例有何不同？本示例使用了两个断言：`EXPECT_EQ` 与 `EXPECT_THROW`。第一个断言检查函数是否给出了期望的输出。注意，`EXPECT_EQ` 不需要第三个参数来控制浮点容差。由于我们在比较整数值，因此无需担心浮点精度问题。

第二个断言检查当传入一个空数组作为参数时，函数是否确实抛出了 `invalid_argument` 类型的异常。类似地，我们可以使用 `EXPECT_NO_THROW` 与 `EXPECT_ANY_THROW` 来分别检查某种类型异常的缺失或存在。

> **提示：** 本书在 GitHub 上的代码仓库包含了目前为止展示的示例。

有关使用 GoogleTest 断言的更多示例，可以在 GitHub 上的 GoogleTest 仓库 [3] 中找到。

### 重构与回归测试套件

测试在帮助我们检查变更是否以及如何影响代码行为方面格外有用。例如，再次拿上一节的 `find_middle()` 函数来说，我们可以想出多种方法来改善其在内存使用或处理时间方面的性能。在不改变特性行为的前提下改善其性能，被称为重构。

要确定一次重构确实没有改变特性的行为，唯一的方法是在实施重构前后运行相当数量的测试，检查输出是否受到影响。在此语境下，这套测试被称为回归测试套件。

深度学习算法的开发始终是一个迭代的过程。在工业开发环境中，回归测试套件对于让开发团队确信代码的演进或回退至关重要。我们将在练习部分进一步探讨这一概念。

## 应对深度学习代码的随机性

正如我们在本章前面所讨论的，部分模型参数是随机初始化的。在实践中，这通过使用某种随机数生成器来实现。执行这一操作有若干不同的方法，但总体而言，它们归属于以下两类之一：

- 从一个小的均匀分布中生成随机值
- 从一个小的正态分布中生成随机值

简单回顾一下，下面是均匀分布的一个示例：

![](images/Figure_3.9.png)

**图 3.9：均匀分布示例**

下面是正态分布的一个示例：

![](images/Figure_3.10.png)

**图 3.10：正态分布示例**

正态分布具有众所周知的钟形，而均匀分布几乎呈矩形。

尽管文献描述了多种不同的分布，但在实践中，编写深度学习算法时最常遇到的还是均匀分布与正态分布。例如，考虑如下所示的 `glorot_initializer` [4]：

```
std::vector<float> glorot_initializer(int fan_in, int fan_out) {

int size = fan_in * fan_out;

float std_dev = sqrt(2. / (fan_in + fan_out));

unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
std::default_random_engine generator (seed);
std::normal_distribution<float> distribution(.0, std_dev);

std::vector<float> result(size);
std::generate(result.begin(), result.end(), [&generator, &distribution]() { return distribution(generator); });

return result;
}
```

这个函数生成一个填充了随机数的向量。这些数字从一个均值为零、标准差由下式给出的正态分布中抽取：

![](images/Figure_3.11.png)

**图 3.11：Glorot 标准差**

看着 `glorot_initializer()`，我们或许会想：既然每次调用最终都会得到一个不同的向量，我们该如何测试这样一个函数呢？

一种（糟糕的）替代方案是像下面这样控制随机性种子：

```
unsigned seed = 1234;
```

这将使随机生成变得可复现。尽管这种方法有时对于一次性的评估是有效的，但将其应用于整个测试套件却是一个方法学上的错误，它违背了测试之间相互独立的原则。在实际操作中，使用这种方法会使我们的套件存在缺陷。

测试随机性特性的正确方法是使用假设检验，如下一节所述。

## 理解假设检验

假设检验是一种常见且简单的统计流程，用于帮助我们判断手头的数据是否支持关于一个或多个统计参数的某种假设。最流行的假设检验是 t 检验，或称学生检验 [5]，它用于验证样本均值。

在假设检验中，我们定义两个互斥的假设：

- 原假设（NULL hypothesis）：关于某个假定为真的总体参数的陈述。
- 备择假设（alternative hypothesis）：基本上是原假设的否定。

假设检验建立了一套例行流程，用于拒绝或不拒绝原假设。注意，"不拒绝"假设不同于说"该假设为真"。

> **注：** 假设检验的核心思想是判断数据是否携带了足够的证据来拒绝原假设。如果不足以拒绝，我们不能确切地说原假设为真，只能说没有证据表明它为假。

因此，假设检验的输出是以下两种结果之一：

- 原假设被拒绝
- 原假设未被拒绝

一个未被拒绝的原假设并不意味着一个为真的原假设。在实践中，我们可以使用足够的数据与合理的置信区间，使检验尽可能可靠。让我们看看如何用它来验证 `glorot_initializer()` 函数。

### 使用假设检验验证 Glorot 初始化器

我们将进行两项假设检验来验证 `glorot_initializer()`。第一项将提出如下原假设：

```
The standard deviation of the resulting weights is std_dev = sqrt(2 / (fan_in + fan_out))
```

一旦我们发现这一假设未被拒绝，我们就可以进行第二项假设检验，检查如下假设：

- 所得权重（weights）的均值为零

我们的想法是使用 GoogleTest 单元测试来自动化这些假设检验，如下所示。

### 检验数据的标准差与均值

用于检验标准差最流行的统计检验是卡方检验 [5]。运行此类检验的要求之一，是懂得如何计算概率密度函数（PDF）。如前所述，C++ 没有这些 PDF 的内置实现（也不应该有）。因此，我们最终有两种选择：自己实现这些 PDF，或者使用第三方库。让我们采用后一种方法，使用 Boost 统计头文件 [6]：

```
#include <boost/math/distributions/chi_squared.hpp>
#include <boost/math/distributions/students_t.hpp>

using namespace boost::math;

/**
* 原假设为：样本标准差（sample_std）等于总体标准差（population_std）
*
* 如果原假设被拒绝，该函数返回 true
*/
bool chi_squared_test(float population_std, float sample_std, int sample_size, float confidence)
{
float variance_rate = sample_std / population_std;
variance_rate = variance_rate * variance_rate;
float t_stat = (sample_size - 1) * variance_rate;

chi_squared distro(sample_size - 1);

float upper_limit = quantile(complement(distro, confidence / 2));
float lower_limit = quantile(distro, confidence / 2);

return t_stat > upper_limit && t_stat < lower_limit;

}
```

上面的函数实现了卡方检验。其输入为：

- 总体标准差
- 样本标准差
- 样本大小
- 一个阈值系数，通常设为 0.05

该函数在统计意义上检查样本标准差与总体标准差是否等价，并采用所提供的置信水平。当原假设被拒绝时，该函数返回 `true`。

类似地，我们可以使用 t 检验来检查样本均值与总体均值：

```
/**
* 原假设为：样本均值（sample_mean）等于总体均值（population_mean）
*
* 如果原假设被拒绝，该函数返回 true
*/
bool t_test(float population_mean, float sample_mean, float sample_std_dev, int sample_size, float confidence)
{
float diff = sample_mean - population_mean;

float t_stat = diff * sqrt(double(sample_size)) / sample_std_dev;

unsigned degree_of_freedom = sample_size - 1;
students_t distro(degree_of_freedom);
float q = cdf(complement(distro, fabs(t_stat)));

float confidence _2 = confidence / 2.;

return q < confidence _2;

}
```

一旦手头有了这两个检验，我们就可以用 GoogleTest 定义一个单元测试，来检查我们的 `glorot_initializer()` 实现所给出的标准差与均值：

```
TEST(CheckGlorot, StatCases)
{
int fan_in = 6;
int fan_out = 5;

auto weigths = glorot_initializer(fan_in, fan_out);

const int N = weigths.size();

EXPECT_EQ(N, fan_in * fan_out);

float sum = std::accumulate(weigths.begin(), weigths.end(), 0.0);
float weight_mean =  sum / N;

float acc = 0.0;

auto differ = [&acc, &weight_mean](const float val) {
const float diff = val - weight_mean;
acc += diff * diff;
};

std::for_each(weigths.begin(), weigths.end(), differ);

float actual_stdev = sqrt(acc / (N - 1));

float expected_stddev = sqrt(2. / (fan_in + fan_out));

bool std_dev_rejected = chi_squared_test(expected_stddev, actual_stdev, N, 0.05);

if (std_dev_rejected) {
FAIL() << "The weights standard deviation do not look like expected by the Glorot initializer";
}

bool mean_rejected = t_test(0., weight_mean, actual_stdev, N, 0.05);

if (mean_rejected) {
FAIL() << "The weights mean do not look like expected by the Glorot initializer";
}

}
```

构建并运行后，我们得到如下输出：

![](images/Figure_3.12.png)

**图 3.12：运行 Glorot 初始化器测试**

不同的统计分布需要不同的统计检验。一般而言，使用的是同一套假设检验框架。两点区别在于 `t_test` 统计量以及临界极限的计算方式。

## 测试驱动开发

至此，测试在深度学习开发中扮演非常关键的角色已十分明确。有些人极为重视测试，以至于将它们置于开发流程的最顶端。TDD，即测试驱动开发（Test-Driven Development）[7] 的缩写，是一套用于落实这一概念的实践方法。

简而言之，使用 TDD 来开发深度学习算法包含四个阶段：

1. 概念理解：团队学习理论基础、文献与基准。
2. 单元测试实现：开发者编写单元测试，以验证算法必须如何以及怎样行为。由于算法本身尚未实现，测试在初期会失败。这一步基本上就是将理论需求转化为软件。
3. 算法实现：以测试为参照来实现算法。目标是开发出一批满足测试中所设定精确要求的代码。
4. 重构：一旦算法实现通过了所有测试，开发团队便可以将精力集中在改进与优化上。

这一过程在下面的图中以图示方式呈现：

![](images/Figure_3.13.png)

**图 3.13：TDD 循环**

如今，越来越多的机器学习开发团队将 TDD 作为一种方法论来使用，无论其业务成熟度或起步程度如何。

## 本章小结

在本章中，我们讨论了测试在深度学习算法开发中的重要性。我们讨论了评估深度学习代码深受其组件高度适应性的影响，这一方面使得识别 bug 成为一项挑战。我们学习了如何使用 GoogleTest 框架来构建单元测试以应对这一问题。

此外，我们谈到了随机性对深度学习代码的影响，以及这一方面如何使编写可复现的测试变得困难。我们引入了假设检验这一技术来克服这一问题，从而编写出健壮、可复现的测试套件。

在下一章中，我们将开始本书的第二部分，在那里我们将学习如何实现深度学习组件，例如卷积与激活函数。

## 练习

1. 考虑如下一个称为 ReLU 的流行激活函数示例：

![](images/Figure_3.14.png)

**图 3.14：ReLU 激活函数**

现在，考虑如下实现：

```
float ReLU(float z)
{
return (z > 0.f) ? z : 0.f;
}
```

绘制一张 ReLU 的曲线图，并编写一个测试，以检查上面的实现是否确实正确。

```
Consider the function find_middle()as follows:
int find_middle(const std::vector<int> & arr) {

    const size_t N = arr.size();

    if (N == 0) {
        throw std::invalid_argument("cannot find the median of an empty vector");
    }

    std::vector<int> copy = arr;

    std::sort(copy.begin(), copy.end());

    int result = copy[N/2];

    if (N % 2 == 0) {
        result += copy[(N - 1)/2];
        result /= 2;
    }

    return result;

}
```

由于我们在 *第 9 行* 对向量做了一次完整的副本，上面的实现具有 `O(N)` 的空间复杂度。而 *第 11 行* 的排序步骤使这个函数在时间上的代价至少为 `O(N log N)`。

是否有可能改善这些计算代价？如果可以，请重构 `find_middle()` 来实现这一点。设想必要的测试以保证新版本的正确性，并对两种实现施用相同的测试。

```
Consider the following weight initializer:
std::vector<float> uniform_initializer(int size, float from, float to) {

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::default_random_engine generator (seed);
    std::uniform_real_distribution<double><float> distribution(from, to);

    std::vector<float> result(size);
    std::generate(result.begin(), result.end(), [&generator, &distribution]() { return distribution(generator); });

    return result;
}
```

使用 Boost，编写一个统计检验来检查这一实现。

## 参考文献

[1] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[2] Pezzè & Young, Software Testing and Analysis, Wiley, 2007.

[3] GoogleTest Framework, available at **https://github.com/google/googletest**

[4] Glorot & Bengio, Understanding the difficulty of training deep feedforward neural networks, Proceedings of Machine Learning Research, 2010.

[5] John Mandel, The statistical Analysis of Experimental Data, John Wiley & Sons, 1964

[6] Boost statistical distributions, available at **https://www.boost.org/doc/libs/1_79_0/libs/math/doc/html/dist.html**

[7] Kent Beck, Test-Driven Development by Example, Addison Wesley, 2002.

加入本书的 Discord 空间

加入本书的 Discord 工作区以获取最新更新、优惠、全球技术动态、新版本发布以及与作者的交流活动：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 4 章　实现卷积

## 引言

卷积是深度学习中最具标志性的运算。它是每一个高性能现代 ML 系统的核心组件，使我们能够构建在各类复杂任务中超越人类表现的大规模模式识别系统。在本章中，我们将介绍这一运算，从零开始实现该算法，或借助 Eigen Tensor API 来实现它。

## 本章结构

本章的路线图如下：

- 卷积简介
- 实现 2D 卷积
- 使用填充
- 图像中的边缘检测
- 使用张量实现卷积
- 在 C++ 中使用张量
- 张量卷积
- 步幅
- 使用 Eigen Tensor API 进行填充

## 学习目标

学完本章后，你将能够从头编写代码或使用 Eigen Tensor API 来实现 2D 卷积。你将理解填充（padding）与步幅（stride）等必须掌握的概念。最后，你还将了解卷积如何被用于执行复杂的模式识别任务。

## 卷积简介

在深度学习领域，卷积 [1] 是使用两个称为张量（tensor）的网格状操作数计算得到的二元运算。卷积的结果同样是一个张量。入门卷积的一个好方法是从矩阵开始。请查看以下示例（如图 4.1 和图 4.2 所示），其中我们将一个 6×6 的输入矩阵与一个 3×3 的卷积核进行卷积，从而生成一个 4×4 的输出矩阵：

![](images/Figure_4.1.png)

**图 4.1：计算卷积（第 1 部分）**

![](images/Figure_4.2.png)

**图 4.2：计算卷积（第 2 部分）**

由于矩阵是二维网格，这种类型的卷积通常被称为 2D 卷积。在这种模式下，卷积核在输入矩阵上滑动，从而生成输出矩阵 [3]。

该示例展示了卷积的运算机制。在每一步中，我们计算卷积核与输入矩阵对应区域之间的点积，以获得输出矩阵的一个系数。

简而言之，输出矩阵的每个系数，都等于卷积核与输入矩阵相应子区域之间逐系数相乘（coefficient-wise multiplication）后的求和结果 [2]。

在示例中，输出矩阵的系数 (0,0) 的求法如下：

![](images/Figure_4.3.png)

**图 4.3：计算系数 (0,0)**

系数 (1,1) 的求法如下：

![](images/Figure_4.4.png)

**图 4.4：计算系数 (1,1)**

当输出矩阵的所有系数都按照上述方式计算完毕后，卷积即告结束。

输出的维度由以下公式给出：

![](images/Figure_4.5.png)

**图 4.5：计算输出维度**

在该公式中，k 是卷积核的边长，m 是输入矩阵的行数，n 是输入矩阵的列数。卷积核总是正方形，k 通常是一个较小的奇数，例如 3、5、7 或 11。

> **注：**正如 [3] 所指出的，关于 ML 中“卷积”这一术语的使用存在一定争议。事实上，在数学和信号处理术语中，卷积是一种略有差异的运算，而 CNN 中实际使用的运算更准确地应被称为互相关（cross-correlation）。尽管如此，机器学习界仍沿用“卷积”一词来代表本章所描述的运算。

## 实现 2D 卷积

实现卷积有多种方式，各自在计算代价和数值稳定性方面各有优劣。让我们从一个使用常规 for 循环的直接方案开始：

```
auto Conv_2D = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& K)
{
const int k_rows = K.rows();
const int k_cols = K.cols();
const int rows = (X.rows() - k_rows) + 1;
const int cols = (X.cols() - k_cols) + 1;

Eigen::MatrixXd res = Eigen::MatrixXd::Zero(rows, cols);

for (int i = 0; i < rows; ++i)
{
for (int j = 0; j < cols; ++j)
{
double sum = X.block(i, j, k_rows, k_cols).cwiseProduct(K).sum();
res(i, j) = sum;
}
}

return res;
};
```

这是我们关于卷积的第一个版本。如前所述，我们让卷积核在输入矩阵上滑动，计算卷积核系数与输入矩阵相应区域之间的点积。

让我们调用 `Conv_2D` 函数来分析结果：

```
auto Conv_2D = ...;

int main(int, char **)
{
Eigen::MatrixXd K(3, 3);
K <<
-1, 0, 1,
-1, 0, 1,
-1, 0, 1;

Eigen::MatrixXd X(6, 6);
X << 3, 1, 0, 2, 5, 6,
4, 2, 1, 1, 4, 7,
5, 4, 0, 0, 1, 2,
1, 2, 2, 1, 3, 4,
6, 3, 1, 0, 5, 2,
3, 1, 0, 1, 3, 3;

auto out = Conv_2D(X, K);

std::cout << “Kernel:\n” << K << “\n\n”;
std::cout << "Input:\n" << X << "\n\n";
std::cout << "Convolution:\n" << out << "\n";

return 0;
}
```

上述代码输出以下结果：

![](images/Figure_4.6.png)

**图 4.6：调用 Conv_2D**

至少到目前为止，代码输出了预期的结果。在本书迄今的示例中，需要指出一个重要的细节：输出矩阵总是小于输入矩阵。这种尺寸的缩减有时并不理想。我们可以使用填充来避免这种行为。

## 使用填充

我们可以通过在输入矩阵四周添加人工的空白系数来避免输出矩阵的缩减：

![](images/Figure_4.7.png)

**图 4.7：使用填充**

这种方法被称为填充（padding）。像这样的卷积被称为带填充的卷积（padded convolutions）。当卷积使用填充，使得输出矩阵与输入矩阵具有完全相同的维度时，我们称之为 SAME 填充。而原始的零填充卷积，即输出小于输入的卷积，被称为 VALID 卷积。

下图是一个 SAME 填充卷积的示例：

![](images/Figure_4.8.png)

**图 4.8：SAME 填充**

实现填充需要一点额外的工作。请考虑以下带填充卷积的第一个、也是最朴素的版本：

```
auto naive_Padded_Conv_2D = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& K, int padding)
{
int K_rows = K.rows();
int K_cols = K.cols();
int rows = X.rows() - K_rows + 2*padding + 1;
int cols = X.cols() - K_cols + 2*padding + 1;

Eigen::MatrixXd pad = Eigen::MatrixXd::Zero(X.rows() + 2*padding, X.cols() + 2*padding);
pad.block(padding, padding, X.rows(), X.cols()) = X;

Eigen::MatrixXd res = Eigen::MatrixXd::Zero(rows, cols);

for(int i = 0; i < rows; ++i)
{
for(int j = 0; j < cols; ++j)
{
double sum = pad.block(i, j, K_rows, K_cols).cwiseProduct(K).sum();
res(i, j) = sum;
}
}

return res;
};
```

尽管这段代码确实完成了任务，但在我们继续推进之前，必须解决一些内存方面的顾虑。这里主要的问题在于第 8 行和第 9 行，我们为容纳填充区域中的数据而分配了一个更大的空白矩阵，耗费了大量内存。

更好的实现可以利用索引来控制填充行为：

```
auto Padded_Conv2D = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& K, int padding)
{
const int X_rows = X.rows();
const int X_cols = X.cols();
const int K_rows = K.rows();
const int K_cols = K.cols();

if (X_rows < K_rows) throw std::invalid_argument("The input has less rows than the kernel");
if (X_cols < K_cols) throw std::invalid_argument("The input has less columns than the kernel");

const int rows = X_rows - K_rows + 2*padding + 1;
const int cols = X_cols - K_cols + 2*padding + 1;

auto fitting_dims = [&padding](int pos, int k, int length)
{
int input = pos - padding;
int kernel = 0;
int size = k;
if (input < 0)
{
kernel = -input;
size += input;
input = 0;
}
if (input + size > length)
{
size = length - input;
}
return std::make_tuple(input, kernel, size);
};

Eigen::MatrixXd res = Eigen::MatrixXd::Zero(rows, cols);

for(int i = 0; i < rows; ++i)
{
const auto [input_i, kernel_i, size_i] = fitting _dims(i, K_rows, X_rows);
for(int j = 0; size_i > 0 && j < cols; ++j)
{
const auto [input_j, kernel_j, size_j] = fitting _dims(j, K_cols, X_cols);
if (size_j > 0)
{
auto input_roi = X.block(input_i, input_j, size_i, size_j);
auto in_kernel = K.block(kernel_i, kernel_j, size_i, size_j);
result(i, j) = input_roi.cwiseProduct(in_kernel).sum();
}
}
}
return res;
};
```

这个带填充 2D 卷积的新版本（就地实现）要好得多，因为我们不再分配另一个矩阵来控制填充。让我们看看它实际运行的效果：

```
auto Padded_Conv_2D = ...;

int main(int, char **)
{
Eigen::MatrixXd K(3, 3);
K <<
-1, 0, 1,
-1, 0, 1,
-1, 0, 1;

Eigen::MatrixXd X(6, 6);
X <<
3, 1, 0, 2, 5, 6,
4, 2, 1, 1, 4, 7,
5, 4, 0, 0, 1, 2,
1, 2, 2, 1, 3, 4,
6, 3, 1, 0, 5, 2,
3, 1, 0, 1, 3, 3;

auto out = Padded_Conv_2D(X, K, 1);

std::cout << “Kernel:\n” << K << “\n\n”;
std::cout << "Input:\n" << X << "\n\n";
std::cout << "Convolution:\n" << out << "\n";

return 0;
}
```

这段代码输出以下结果：

![](images/Figure_4.9.png)

**图 4.9：运行 SAME 填充示例**

现在，使用 SAME 填充后，我们可以注意到输入矩阵和输出矩阵具有相同的尺寸。

此时，你也许会好奇卷积如何能够解决如此多的复杂问题。确实，尽管它是一个非常简单的运算，卷积却极其强大。让我们用它来自动检测图像中的特征。

### 深度学习中的 OpenCV

本书中讨论的许多示例都使用图像来为深度学习模型提供数据。将图像作为数据源在 ML 中扮演着核心角色，并拥有其专属的领域——计算机视觉（computer vision）。

OpenCV [6] 是一个开源库，提供了一套庞大而强大的计算机视觉算法。然而，在本书中，我们仅使用 OpenCV 来执行加载图像、写入图像、旋转、模糊以及颜色变换等简单任务。

以下示例展示了如何使用 OpenCV 加载一张彩色图像，然后对其进行旋转、转换为灰度图，并存储到本地：

```
#include <opencv2/opencv.hpp>

int main(int, char **) {

cv::Mat source = cv::imread("../leds.jpg", cv::IMREAD_COLOR);

cv::Mat rotated, gray;
cv::rotate(source, rotated, cv::ROTATE_90_CLOCKWISE);
cv::cvtColor(rotated, gray, cv::COLOR_BGR2GRAY);

cv::imshow("source", source);
cv::imshow("rotated", rotated);
cv::imshow("gray", gray);

cv::imwrite("leds_rot.jpg", gray);

cv::waitKey();

return 0;

}
```

一旦执行，该程序输出以下结果：

![](images/Figure_4.10.png)

**图 4.10：简单的 OpenCV 示例**

与 Eigen 不同，OpenCV 必须安装在宿主操作系统中。安装 OpenCV 的方式因操作系统、编译器和语言支持而异。我们建议查阅 OpenCV 文档，以了解如何在你的系统中正确安装 OpenCV。

## 图像中的边缘检测

请考虑以下将卷积应用于图像的示例：

```
#include <opencv2/opencv.hpp>
#include <opencv2/core/eigen.hpp>

int main(int, char **) {

auto Padded_Conv2D = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& K, int padding){
// 省略
};

Eigen::MatrixXd G_x(3, 3), Gy(3, 3);

G_x <<
1., 0., -1.,
2., 0., -2.,
1., 0., -1.;

G_y <<
1., 2., 1.,
0., 0., 0.,
-1., -2., -1.;

cv::Mat src = cv::imread("../chess.jpg", cv::IMREAD_COLOR);
cv::Mat img;
cv::cvtColor(src, img, cv::COLOR_BGR2GRAY);
Eigen::MatrixXd X;
cv::cv2eigen(img, X);

const int padding = (G_x.rows() - 1) / 2;
auto G_x_conv = Padded_Conv2D(X, G_x, padding);
auto G_y_conv = Padded_Conv2D(X, G_y, padding);

cv::Mat temp, G_x_res, G_y_res;

cv::eigen2cv(G_x_conv, temp);
temp.convertTo(G_x_res, CV_8UC1);

cv::eigen2cv(G_y_conv, temp);
temp.convertTo(G_y_res, CV_8UC1);

cv::imshow("source", src);
cv::imshow("gray scale", img);
cv::imshow("applying Gx", G_x_res);
cv::imshow("applying Gy", G_y_res);

cv::waitKey();

return 0;

}
```

这段代码使用了两个著名的卷积核，分别称为 Sobel Gx 和 Gy [4]：

![](images/Figure_4.11.png)

**图 4.11：Sobel 卷积核**

Sobel 卷积核能够捕捉灰度图像中的垂直与水平边缘，如下图所示：

![](images/Figure_4.12.png)

**图 4.12：垂直与水平边缘检测**

无论是垂直还是水平边缘，它们都是表示物体边界的特征。事实上，图像具有多种不同类型的特征，例如纹理和形状。这些特征被我们的眼睛和大脑直观地捕捉，从而生成我们在日常生活中所处理的语义化物体。

Sobel 卷积核示例所揭示的是：除了生物，卷积同样能够检测图像中的特征。这一发现引出了两个重要问题：

- 我们应该使用哪个卷积核来检测某个特征？
- 检测某种模式（例如人脸）时，哪个特征才是相关的？

ML 背后的动机，正是通过使用一种称为模型训练（model training）的自主流程来回答此类问题。正如后续章节将讨论的那样，我们将开发可靠的训练例程，以给定训练数据集自动识别出相应的卷积核。

## 使用张量实现卷积

到目前为止，我们一直使用矩阵来运行卷积。在本节中，我们将介绍一个对深度学习编程非常重要的概念：张量。

张量 [3] 是网格状的数据结构，它将向量和矩阵的概念推广到任意数量的轴。下图展示了具有不同阶数（rank）的多个张量示例：

![](images/Figure_4.13.png)

**图 4.13：具有不同阶数的张量示例**

在现实世界中，张量是深度学习算法中表示数据的主要方式。从这一点开始，我们将在深度学习代码中尽可能地使用张量。

## 在 C++ 中使用张量

与矩阵一样，C++ 并没有内置的张量实现。幸运的是，我们一直使用的矩阵库 Eigen 拥有一个张量模块 [5]。请查看以下使用示例：

```
#include <unsupported/Eigen/CXX11/Tensor>

int main(int, char **)
{

// 分配一个 3 阶张量
Eigen::Tensor<int, 3> my_tensor(2, 3, 4);

// 将所有系数设置为 42
my_tensor.setConstant(42);

std::cout <<
"my_tensor:\n\n" << my_tensor
<< “\n\n”;

std::cout <<
"tensor size is " << my_tensor.size()
<< "\n\n";

return 0;
}
```

这段代码输出如下结果：

![](images/Figure_4.14.png)

**图 4.14：运行张量示例**

下面这行代码：

```
Eigen::Tensor<int, 3> my_tensor(2, 3, 4);
```

定义并分配了保存一个三维张量对象所需的内存：

![](images/Figure_4.15.png)

**图 4.15：包含 24 个系数的 3 阶张量对象**

由于维度为 2、3 和 4，该张量共持有 `2 x 3 x 4 = 24` 个内存位置。每个位置被称为一个系数（coefficient）。

> **提示：**我们建议你阅读张量模块文档 [5]，以进一步了解如何在 Eigen 中初始化和使用张量。

Eigen 张量模块是被采用最广泛的 unsupported/Eigen 特性之一。根据 Eigen Gitlab 仓库的日志，维护团队一直在持续修复并改进这一模块，它被用于 Google 的 TensorFlow 框架的核心部分以及众多其他库和系统之中。

## 张量卷积

到目前为止，我们都是自己实现卷积版本。然而，Eigen 张量模块自带一个现成、便捷的内置实现，随时可用。请查看以下示例：

```
Eigen::Tensor<float, 4> X(1, 6, 6, 3);
X.setRandom();

std::cout << “input dims:\n\n” << X << “\n\n”;

Eigen::Tensor<float, 2> K(3, 3);
K.setRandom();

std::cout << “kernel dims:\n\n” << K << “\n\n”;

Eigen::Tensor<float, 4> out(1, 4, 4, 3);

Eigen::array<int, 2> dim({1, 2});
out = X.convolve(K, dim);

std::cout << "output dims:\n\n" << out << "\n\n";
```

这段代码生成以下输出：

![](images/Figure_4.16.png)

**图 4.16：在 Eigen 中使用张量卷积**

Eigen 张量 API 允许我们使用更复杂的卷积，例如步幅（stride）、填充（padding）、膨胀（dilatation）等。下一节将介绍其中一些特性。

## 步幅

步幅是张量代码中常见的一种特性，它提供了对原始张量的一种缩减视图。步幅的工作原理是以一个预设的数字跳过某些元素，这个数字被称为步幅（stride）。请查看以下示例：

![](images/Figure_4.17.png)

**图 4.17：使用步幅**

我们可以在 Eigen 中如下使用步幅：

```
int main() {
Eigen::Tensor<int, 2> A(4, 5);
A.setValues({
{1, 2, -1, 0, 1},
{4, 1, 2, -1, 2},
{3, 1, -1, 1, -2},
{-2, 1, 5, 4, 0}
});

Eigen::array<Eigen::DenseIndex, 2> strides({3, 2});
Eigen::Tensor<int, 2> B = A.stride(strides);

std::cout << “A is\n\n” << A.dimensions() << “\n\n” << A << “\n\n”;
std::cout << “B is\n\n” << B.dimensions() << “\n\n” << B << “\n\n”;
return 0;
}
```

这段代码输出：

![](images/Figure_4.18.png)

**图 4.18：运行步幅示例**

值得注意的是，`stride()` 运算实际上并不会创建另一个更小的张量。事实上，该运算仅提供对原始张量的一个视图（view）。

> **注：**大多数 Eigen 张量函数以即时（eager）方式运行。这意味着，函数返回的并非一个实际的张量，而是一个知晓如何计算所得张量的对象。以这种方式工作，使 Eigen 能够通过减少冗余执行来优化整体性能。作为代价，这种方式使得代码更难以调试，并且实现起来略微复杂一些。请参阅此链接了解更多细节：

## 使用 Eigen Tensor API 进行填充

与步幅类似，我们可以使用 Eigen 创建张量的一个带填充视图，如下所示：

```
Eigen::Tensor<int, 2> A(2, 3);
A.setValues({{0, 100, 200}, {300, 400, 500}});

Eigen::array<std::pair<int, int>, 2> padding;
padding[0] = std::make_pair(0, 1);
padding[1] = std::make_pair(2, 3);

Eigen::Tensor<int, 2> B = A.pad(padding);

std::cout << "A is\n\n"
<< A.dimensions() << “\n\n” << A << “\n\n”;
std::cout << "B is\n\n"
<< B.dimensions() << “\n\n” << B << “\n\n”;
```

其输出如下结果：

![](images/Figure_4.19.png)

**图 4.19：运行填充示例**

Eigen 张量 API 支持多种不同的运算，例如归约（reductions）、缩并（contractions）、广播（broadcasting）、重塑（reshaping）等等。

> **提示：**查看以下链接以获取张量内置操作的完整列表与示例：**https://eigen.tuxfamily.org/dox-devel/unsupported/eigen_tensors.html**

## 本章小结

本章介绍了卷积——深度学习中最重要的一类运算之一。我们学习了如何使用矩阵实现一个带填充版本的 2D 卷积，并最终学会了如何使用 Eigen 张量 API 来计算相同的运算，不过是用高阶张量对象来完成。

此外，我们讨论了使用 Sobel 卷积核检测图像特征的示例。该示例为卷积在解决复杂模式识别任务中的适用性提供了有价值的洞见。

在下一章中，我们将继续实现深度学习模型的旅程。具体而言，我们将介绍全连接层（fully connected layers），并使用 Eigen 张量来实现它们。

## 练习

1. 写出用以计算 2D 卷积输出维度的公式：给定 (m, n) 为输入矩阵的形状，k 为正方形卷积核的边长，p 为所设置的填充量，s 为步幅。
1. 编写一个程序，给定维度为 (a, b, 3) 的 3 阶输入矩阵以及一个边长为 k 的 2D 卷积核，计算其 2D 卷积。注意 a 和 b 始终大于 k。
1. 我们已经看到，填充有助于避免输出矩阵尺寸的缩减。使用填充是否还有其他动机？如果有，请用简单的语言加以解释。
1. 请再次考虑使用 Sobel 卷积核检测边缘的示例。列出在此类问题中使用步幅的优缺点。

## 参考文献

[1] Aggarwal, Neural Networks and Deep Learning, Chapter 8, Convolutional Neural Network, Springer, 2018.

[2] Dumoulin & Visin, A guide to convolution arithmetic for deep learning, 2018.

[3] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[4] Szeliski., Computer Vision: Algorithms and Applications, 2010.

[5] Eigen Tensor API, available at **https://eigen.tuxfamily.org/dox/unsupported/group__CXX11__Tensor__Module.html**

[6] Introduction to OpenCV, available at **https://docs.opencv.org/4.x/df/d65/tutorial_table_of_content_introduction.html**

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者交流的机会：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 5 章　编写全连接层

## 引言

本章介绍全连接（FC）层，它是任意人工神经网络（ANN）的核心组成部分。全连接层是构建 ANN 最早采用的方法，至今仍是任何现代深度学习模型不可或缺的部分，尤其是在定义网络的最后一部分元素时。在本章中，我们将描述全连接层，并学习如何使用它们来构建最早的一类神经网络——多层感知机（MLP）模型。

## 本章结构

本章的内容路线如下：

- 使用人工神经网络的意义
- 实现我们的第一个神经网络
- 计算层的（输出）值
- 调用激活函数
- 使用批量进行前向传播
- 使用多维数组作为输入
- 计算模型大小
- 展平张量

## 学习目标

读完本章后，你将能够使用张量实现全连接层。你还将理解如何使用前向传播算法在神经网络上执行计算，并用 C++ 的 Lambda 表达式来实现这一操作。

## 使用人工神经网络的意义

在开始之前，我们不妨先问一句：为什么是神经网络？确实，机器学习有许多不同的模型类型 [1]，例如决策树、贝叶斯网络、随机森林、支持向量机、遗传算法……当然，还有人工神经网络。为什么我们只讨论后者呢？

这个问题的答案在 *第 1 章《深度学习编程导论》* 中已经部分给出。在那里我们讨论过，深度学习在某种程度上是机器学习的一个子集。事实上，尽管机器学习领域研究范围广泛的各类模型，但深度学习社区主要聚焦于将人工神经网络作为一种基础来使用。这意味着，过去 15 年里开发的许多尖端技术，都是传统神经网络模型（称为多层感知机，MLP）的变体——更确切地说，是更深层次的扩展。

多层感知机基本上就是只由全连接层构成的神经网络。现在让我们进一步了解它们。

## 实现我们的第一个神经网络

请再次考虑我们在 *第 1 章《深度学习编程导论》* 中绘制的网络示例：

![](images/Figure_5.1.png)

**图 5.1：包含全连接层的 4 层神经网络**

该网络仅由全连接层构成，也称为 Dense 层。我们如何使用这样一个网络来求得给定输入 X 的输出呢？我们使用前向传播，如下所示 [2]：

![](images/Figure_5.2.png)

**图 5.2：前向传播计算**

在前向传播中，我们首先计算输入层的（输出）值。然后，利用输入层的值求得第二层的值。我们重复这一过程，直到求出最后一层（称为输出层）的值。最终，输出层的值就是给定输入 X 时网络的输出。这一流程在下面的伪代码中进行了描述：

![](images/Figure_5.3.png)

**图 5.3：前向传播伪代码**

这段伪代码引入了一些新元素，例如偏置 `b` 和激活函数 `act`。我们将在后面讨论这些术语。

## 计算层的（输出）值

为了计算输入 X 对应的网络输出，第一步是计算第一层的值。输入层 L0 的值由下式给出：

![](images/Figure_5.4.png)

**图 5.4：计算输入层**

这个公式本质上是把 X 的每个系数分配给输入层中的一个神经元。当然，要使该式成立，X 中系数的个数必须等于输入层中神经元的个数。

一旦我们用 X 填满了输入层，就可以求出后续各层的值。我们将其中一个后续层称为 Li。Li 中各神经元的（输出）值由下式给出：

![](images/Figure_5.5.png)

**图 5.5：计算第 Li 层**

其中：

- Li-1 是上一层各神经元的（输出）值；
- Wi 是表示层 Li 与 Li-1 之间连接的权重矩阵，以及
- b 是偏置数组。

运算 × 是传统的矩阵乘积，而 `act()` 是一个激活函数。

## 调用激活函数

到目前为止，本书已经出现过如下一个激活函数的示例 [3]：

```
float sigmoid(float z) {
float result;
if (z >= 45.f)
result = 1.f;
else if (z <= -45.f)
result = 0.f;
else
result = 1.f / (1.f + exp(-z));
return result;
}
```

这个实现只适用于标量值 `z`。由于我们使用的是张量，必须将其包装如下：

```
template <typename T, int _RANK >
auto sigmoid_activation(Eigen::Tensor<T, _RANK>& Z)
{
auto result = Z.unaryExpr(std::ref(sigmoid));
return result;
}
```

调用它：

```
int main(int, char **)
{

Eigen::Tensor<float, 2> A(2, 3);
A.setRandom();

std::cout << “A:\n\n”
<< A << "\n\n";

Eigen::Tensor<float, 2> B = sigmoid_activation(A);

std::cout << “B:\n\n”
<< B << "\n\n";

return 0;
}
```

> **注：** 我们使用了模板函数来定义 sigmoid 激活函数。在 C++ 中，模板是用来定义一组函数的模具。真正的函数要等到编译期才会由编译器生成。

这段代码会输出类似如下的内容：

![](images/Figure_5.6.png)

**图 5.6：调用激活函数**

一旦激活函数准备就绪，我们就可以按如下方式计算层的输出：

```
Eigen::Tensor<float, 1> calc_layer
(const Eigen::Tensor<float, 1> &input, const Eigen::Tensor<float, 2> 
&weights, const Eigen::Tensor<float, 1> &bias) {

Eigen::array<Eigen::IndexPair<int>, 1> op_dims = 
{Eigen::IndexPair<int>(0, 0)};
auto prod = input.contract(weights, op_dims);
Eigen::Tensor<float, 1> Z = prod + bias;

auto result = sigmoid_activation(Z);
return result;
}
```

请注意，我们没有使用 `Eigen::Matrix`，而是使用了 `Eigen::Tensor` 类型的对象。根据文档，`Eigen::Tensor.contract()` 方法是将矩阵乘积推广到多维情形的一种泛化。`bias` 是一个标量向量，在计算神经元的输出时会被加到结果上。

我们可以在下面的调用中看到我们的 `calc_layer()` 函数：

```
int main(int, char **)
{

Eigen::Tensor<float, 1> X(2);
X.setValues({-1.5, 0.4});

Eigen::Tensor<float, 2> W(2, 3);
W.setValues({{1, 2, 3}, {4, 5, 6}});

Eigen::Tensor<float, 1> B(3);
B.setValues({-1, 1, 2});

std::cout << “X:\n\n”
<< X << "\n\n";

std::cout << "W:\n\n"
<< W << "\n\n";

std::cout << “B:\n\n”
<< B << "\n\n";

auto R = calc_layer(X, W, B);

std::cout << “R:\n\n”
<< R << "\n\n";

return 0;
}
```

这个程序会产生如下输出：

![](images/Figure_5.7.png)

**图 5.7：全连接层示例输出**

这个实现是我们编写全连接层的第一次尝试。它仅限于 1 阶输入。也就是说，`calc_layer()` 只能以向量作为输入。在我们实际的程序中，需要一次性计算多个样本的输出，这种技术称为批处理（batching），将在后面描述。

## 使用批量进行前向传播

在上一个例子中，我们对单个样本进行了计算。如果我们要计算的样本有五个不同实例，会怎样呢？当然，一种做法是调用五次 `calc_layer()`：

![](images/Figure_5.8.png)

**图 5.8：顺序前向调用**

这种做法的问题在于，我们没有充分利用底层的大部分计算资源。事实证明，如今的硬件拥有额外的寄存器，让我们能够在对顺序数据执行并行计算，这种技术通常被称为向量化（vectorization）。

> **提示：** 向量化在 *第 1 章《深度学习编程导论》* 中已做过简要介绍。

因此，与其顺序地多次调用，我们可以使用分批矩阵乘法来获得更好的结果，如下所示：

![](images/Figure_5.9.png)

**图 5.9：分批前向调用**

在这种情况下，我们把五个独立的向量聚合起来，形成一个单一的矩阵。注意输出也是一个矩阵。结果就是，我们不再需要在五个独立的向量和一个权重矩阵之间进行五次单独的矩阵乘积，而是最终只对两个矩阵进行一次矩阵乘积。我们上一次的实现只需稍作修改，即可支持这种情况。

值得注意的是，由于 `bias` 是一个一维向量，我们需要对它进行 `broadcast`（广播），才能将其加到批量中的每一个样本上：

![](images/Figure_5.10.png)

**图 5.10：广播偏置**

这并不是我们编写全连接层的最后一次尝试。在收尾之前，我们还需要覆盖输入是多维张量的情况。下一节将对此进行讲解。

## 使用多维数组作为输入

考虑这样一种情况：我们有一个 3 阶张量作为全连接层的输入：

![](images/Figure_5.11.png)

**图 5.11：一个多维输入**

由于它不是二维网格，我们无法像上一种情况那样直接使用传统的矩阵乘积。这里的解决方案是，使用 `reshape`（重塑）将多维批量转换为一个二维网格，同时保持输入张量的最后一维不变：

![](images/Figure_5.12.png)

**图 5.12：将 n 阶输入转换为 2 阶张量**

现在，输入是一个 2 阶张量，终于，我们可以再次对它使用传统的矩阵乘积了。这一算法在下面的模板中实现：

```
template <typename T, int _RANK>
class Dense
{
public:

Dense(Eigen::Tensor<T, 2> _weights,
Eigen::Tensor<T, 1> _bias,
std::function<Eigen::Tensor<T, 2>(const Eigen::Tensor<T, 2> &)> _activation):
weights(std::move(_weights)),
bias(std::move(_bias)),
activation(_activation) {}
virtual ~Dense() {}

virtual Eigen::Tensor<T, _RANK>
evaluate(const Eigen::Tensor<T, _RANK> &input)
{

const auto input_dims = input.dimensions();
const auto weight_dims = this->weights.dimensions();

const int instance_size = input_dims[_RANK - 1];
const int output_size = weight_dims[1];

// 执行一些运行时检查

if (instance_size != weight_dims[0])
throw std::invalid_argument("input size does not match the shape of the weight matrix");

if (this->bias.dimension(0) != output_size)
throw std::invalid_argument("bias size does not match the shape of the weight matrix");

int instances = input.size() / instance_size;

// 将输入张量的阶数调整为二维
Eigen::array<long long int, 2> new_dim({instances, instance_size});
Eigen::Tensor<T, 2> reshaped = input.reshape(new_dim);

Eigen::array<Eigen::IndexPair<int>, 1> contract_dims = {Eigen::IndexPair<int>(1, 0)};
Eigen::Tensor<T, 2> prod = reshaped.contract(weights, contract_dims);

// 广播偏置以匹配输出维度
Eigen::array<long long int, 2> bias_new_dim({1, output_size});
auto bias_reshaped = this->bias.reshape(bias_new_dim);
Eigen::array<long long int, 2> bias_bcast({instances, 1});
Eigen::Tensor<T, 2> bias_broadcast = bias_reshaped.broadcast(bias_bcast);

// 加上偏置
auto Z = prod + bias_broadcast;

// 应用激活函数
auto output = this->activation(Z);

// 将输出重塑为正确的阶数（RANK）
auto result_dims = input_dims;
result_dims[_RANK - 1] = output_size;
auto result = output.reshape(result_dims);

return result;
}

virtual Eigen::Tensor<T, _RANK>
operator()(const Eigen::Tensor<T, _RANK> &input)
{
return this->evaluate(input);
}

private:
Eigen::Tensor<T, 2> weights;
Eigen::Tensor<T, 1> bias;
std::function<Eigen::Tensor<T, 2>(const Eigen::Tensor<T, 2> &)> activation;
};
```

让我们重点看看这段代码中的几个部分。在这里，我们将原始输入重塑为适配一个 2 阶张量：

```
const int instance_size = input_dims[_RANK - 1];
int instances = input.size() / instance_size;
Eigen::array<long long int, 2> new_dim({instances, instance_size});
Eigen::Tensor<T, 2> reshaped = input.reshape(new_dim);
```

下面这段代码用于将输出张量重塑为适配原始张量的阶数：

```
auto result_dims = input_dims;
result_dims[_RANK - 1] = output_size;
auto result = output.reshape(result_dims);
```

请注意，我们再次对偏置进行了广播，以使其适配 2D 网格布局：

```
Eigen::array<long long int, 2> bias_new_dim({1, output_size});
auto bias_reshaped = this->bias.reshape(bias_new_dim);
Eigen::array<long long int, 2> bias_bcast({instances, 1});
Eigen::Tensor<T, 2> bias_broadcast = bias_reshaped.broadcast(bias_bcast);
auto Z = prod + bias_broadcast;
```

请注意，使用重塑后的 2 阶输入张量进行矩阵乘积，得到的也仍然是一个 2 阶张量。正因如此，在返回之前，我们需要将输出重塑为正确的阶数：

![](images/Figure_5.13.png)

**图 5.13：重塑输出**

至此，我们的全连接层已经可以正常工作了。让我们看看如何用它将我们的第一个神经网络构建出来。

## 构建多层感知机

多层感知机（multilayer perceptron）是只由全连接层构成的神经网络 [2]。我们可以用我们的 Dense 类来构建 *图 5.1* 中展示的同一个 MLP：

```
#include <iostream>
#include <random>

#include "fully_connected_layers.hpp"

int main(int, char**)
{
srand((unsigned int) time(0));

auto bias_initializer = [](const int size) {
Eigen::Tensor<float, 1> result(size);
result.setZero();
return result;
};

auto weight_initializer = [](const int rows, const int cols, float range = 0.05f) {
Eigen::Tensor<float, 2> _random(rows, cols);
_random.setRandom();
Eigen::Tensor<float, 2> result = (_random - _random.constant(.5f)) * _random.constant(range);
return result;
};

Dense<float, 2> layer1(weight_initializer(4, 6), bias_initializer(6), sigmoid_activation<float, 2>);
Dense<float, 2> layer2(weight_initializer(6, 4), bias_initializer(4), sigmoid_activation<float, 2>);
Dense<float, 2> output_layer(weight_initializer(4, 2), bias_initializer(2), sigmoid_activation<float, 2>);

auto model = [&](const Eigen::Tensor<float, 2>& X) {
auto l_1 = layer1(X);
auto l_2 = layer2(l_1);
auto result = output_layer(l_2);
return result;
};

Eigen::Tensor<float, 2> input(1, 4);
input.setValues({{-1.5, 0.4, 2.1, -1.2}});

auto output = model(input);

std::cout << "The output is\n\n" << output << "\n\n";

return 0;

}
```

构建并运行这段代码，会产生类似如下的输出：

![](images/Figure_5.14.png)

**图 5.14：网络输出**

当然，因为下面这行代码，每次执行时输出都会略有不同：

```
srand((unsigned int) time(0));
```

这是因为，我们是在随机初始化权重：

```
auto weight_initializer = [](const int rows, const int cols, float range = 0.05f) {
Eigen::Tensor<float, 2> _random(rows, cols);
_random.setRandom();
Eigen::Tensor<float, 2> result = (_random - _random.constant(.5f)) * _random.constant(range);
return result;
};
```

正如我们在 *第 3 章《测试深度学习代码》* 中讨论过的，这种初始随机化是在高维空间中让算法正常工作的一个关键方面。这个概念在下一章中也会更详细地展开。

## 计算模型大小

在构建模型时，一个重要的评价指标是系数（coefficient）的实际数量。对于前面例子中的网络，我们共有 68 个系数：

- 第 1 层：30 个系数（权重矩阵 24 个，偏置 6 个）
- 第 2 层：28 个系数（权重矩阵 24 个，偏置 4 个）
- 输出层：10 个系数（权重矩阵 8 个，偏置 2 个）

对于 `Dense` 层，获取大小非常直接：

```
int size()
{
return this->bias.size() + this->weights.size();
}
```

在实践中，我们使用这个大小来比较不同的模型，并估计它们的性能。

## 展平张量

全连接层在现代神经网络架构中总是出现，通常位于卷积层之后。由于卷积输出的是网格，因此有必要做一些转换。这种转换通常称为展平（flatten）[4]，如下图所示：

![](images/Figure_5.15.png)

**图 5.15：展平 2D 张量**

展平本质上是重塑输入：

```
template <typename T, int _RANK>
auto flatten(const Eigen::Tensor<T, _RANK> &input) {

const auto input_dims = input.dimensions();

const int batch_size = input_dims[0];
int instance_size = input.size() / batch_size;

Eigen::array<long long int, 2> new_dim({batch_size, instance_size});
Eigen::Tensor<T, 2> result = input.reshape(new_dim);

return result;
}
```

`flatten()` 将多维网格转换为线性网格。请注意，该操作把第一个维度当作批大小，并不对它做改变。请看下面的使用示例：

```
int main(int, char**)
{
Eigen::Tensor<float, 3> input(10, 3, 3);
input.setRandom();

std::cout << "Intput dimensions are: " << input.dimensions() << "\n\n";

auto output = flatten(input);

std::cout << "Output dimensions are: " << output.dimensions() << "\n\n";

return 0;

}
```

这段代码会输出如下结果：

![](images/Figure_5.16.png)

**图 5.16：使用 flatten 函数的示例**

## 本章小结

在本章中，我们介绍了全连接层，并用它们构建了我们的第一个神经网络。我们已经看到，神经网络是深度学习中的一个核心概念。在像这样的模型中，计算从称为输入层的初始层开始，一直进行到称为输出层的最后一层。

我们还学习了如何使用批量来设置输入，借助向量化帮助实现更好的处理资源利用。

在下一章中，我们将学习网络训练算法的基础，实现不同的代价函数，并学习如何利用它们从数据中拟合模型。

## 练习

1. 考虑如下一个 MLP 网络的示意图：

![](images/Figure_5.17.png)

**图 5.17：练习 1 的网络**

确定该网络中的系数总数（务必把偏置也包含在内）。提示：不要去数连接。改为通过统计神经元的数量来计算。

2. 再次考虑上一个网络。但这一次，输入层不再是 12 个神经元，而是多了 10 倍，即有 120 个神经元。同时假设第一个隐藏层现在有 100 个神经元。计算系数的总数，并将其与上一问得出的数量进行比较。

3. 考虑如下 MLP 网络：

![](images/Figure_5.18.png)

**图 5.18：练习 3 的网络**

其中，每个权重值都用红色标出。假设各层使用 sigmoid 作为激活函数，对输入 X = [x0, x1, x2, x3] = [5.1, 3.5, 1.4, 0.2] 计算网络的输出 Y = [y0, y1]。假设所有偏置值均为零。

## 参考文献

[1] Mitchell, Machine Learning, McGraw-Hill, 1997.

[2] Haykin, Neural Networks: A Comprehensive Foundation, Prentice Hall, 1999.

[3] Bishop, Pattern Recognition and Machine Learning, Springer, 2006.

[4] Flatten layer, Keras API, available at **https://keras.io/api/layers/reshaping_layers/flatten/**

加入本书的 Discord 社区

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新书发布以及与作者交流的机会：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 6 章　通过最小化代价函数学习

## 引言

利用经验来提升性能的能力，是任何人工智能系统的关键特征；数十年来，这一能力一直在一个被称为机器学习的专门领域中被研究。在本章中，我们将定义什么是机器学习语境下的"学习"，并利用这个定义来建立一种实现该定义的算法。

## 本章结构

本章路线图如下：

- 理解什么是学习
- 寻找良好的函数近似
- 介绍其他代价函数

## 学习目标

读完本章，你将能够实现代价函数，并理解它们在训练计算机程序去执行复杂任务时所扮演的角色。

## 理解什么是学习

人工智能中的某些概念与社会、生物和物理现象等其他领域中的对应概念如此相似，这一直令我们惊叹。特别是，在上个世纪 [1]，我们已经认识到机器也能够像生物个体学习那样，通过经验以一种极为相似的方式进行学习。1997 年，Tom Mitchell 写下了他著名的机器学习定义 [2]：

*如果一个计算机程序在任务 T 上的性能（由性能度量 P 衡量）随着经验 E 而提升，我们就说该程序从经验 E 中学习，所针对的是某类任务 T。*

这一定义驱动了人类数十年来让计算机程序学习的不懈努力，并最终发展为我们现在所称的深度学习。定义中有三个核心要素：

- 任务
- 经验
- 性能度量

让我们先来讨论计算机程序旨在执行的任务类别都有哪些，以及如何表示它们。

### 将任务定义为函数

下面是一份由计算机执行的常见任务的简短清单 [3]：

- 分类（Classification）：在分类问题中，系统为给定输入分配一个或多个离散值（通常称为类、标签或类别）。这种为输入赋值的行为常被称为预测。最简单的分类器称为二元分类器。二元分类器只能预测两个可能类别中的一个。
- 回归（Regression）：回归与分类相似，仅在输出类型上不同。分类器预测离散值，而在回归问题中，输出是一个或多个连续数值。
- 转写（Transcription）：转写任务也称为序列到序列问题。转写最典型的例子是语言翻译，即把用语言 X 写成的句子改写为用语言 Y 写成的句子。
- 内容生成（Content generation）：如今，人工智能的热潮聚焦于以类人（有时甚至超人）的水平生成内容。一些例子包括自主生成照片、音乐、诗歌、分析报告等。

当然，这份清单甚至连一半都算不上完整。每一天，我们都意识到可以用计算机来应用执行任务的新方式，而这些任务此前只能由人类完成。幸运的是，我们已经找到了一种通用方法来表示计算机执行的任何任务：函数。

函数是一个数学概念，表示两个集合（输入和输出）之间的一种特殊关系（称为映射）。我们可以把函数看作黑盒，向其中投入输入即可得到输出。例如，假设有一个通过人脸来识别人的系统：

![](images/Figure_6.1.png)

**图 6.1：用函数表示一个面部识别系统**

我们可以将这样的系统建模为一个以图像为输入、输出一个标识符的函数。现在，考虑另一个旨在估算把包裹从地点 A 运送到地点 B 所需运费（shipping cost）的系统。我们也可以将此任务建模为函数 F(*A*, *B*)：

![](images/Figure_6.2.png)

**图 6.2：用函数表示运费估算器**

最后，考虑一个语言翻译器。我们可以将其建模为一个以语言 X 写成的句子为输入、返回同一句子用语言 Y 写成的版本的函数：

![](images/Figure_6.3.png)

**图 6.3：表示一个翻译器的函数**

将任务建模为函数，使它们更易于被机器学习算法处理。这种方法最困难的部分在于，我们往往完全不知道函数内部究竟由什么构成。也就是说，我们往往不知道函数的公式（理论无知）。即便我们知道如何计算函数，有时也会面临实际上的顾虑，比如未知参数（实践无知）或不可行的计算代价（实践惰性）。最后，有时函数的定义域过于复杂，以至于无法以确定性方式定义一个函数（理论惰性）。这些是建模系统时更常见的不确定性来源 [1]。

![](images/Figure_6.4.png)

**图 6.4：建模函数时的不确定性来源**

机器学习有一个强有力的替代方案，用以克服我们对函数的无知与惰性：我们可以用函数近似来取代（可能未知的）原函数公式。事实上，寻找获得良好函数近似的方法，是机器学习工程师和研究人员最活跃的关注点。

## 寻找良好的函数近似

假设我们有一个任务 T，并用一个未知函数 F 来表示这个任务：

![](images/Figure_6.5.png)

**图 6.5：一个从 X 映射到 Y 的函数**

这个函数定义了两个集合——输入 X 与输出 Y——之间的关系。让我们假设我们掌握了一些关于 X 与 Y 之间关系的证据（即数据）：

![](images/Figure_6.6.png)

**图 6.6：由成对 X、Y 组成的数据集**

上面的散点图暗示了 X 与 Y 之间存在线性关系。在像这样的二维空间中，线性关系可以用直线很好地表示。换句话说，我们可以用如下这样一个假设函数 H(X) 来近似这些数据：

![](images/Figure_6.7.png)

**图 6.7：一个用来表示我们数据集的假设函数**

到目前为止，H(X) 仍是未知的。不过，我们可以用下图中红色的直线来表示它：

![](images/Figure_6.8.png)

**图 6.8：用一条直线近似我们的数据**

如何找到 H(X)？当然，先验地，我们并不知道 `a` 和 `b` 的值。如果我们做一些猜测会怎样，例如：

![](images/Figure_6.9.png)

**图 6.9：尝试猜测 H(X)**

H0 和 H1 是关于 H(X) 的两个不同猜测。问题是，H0 或 H1 在近似 H(X) 时表现如何？在机器学习中，我们可以用代价函数来解决这类问题。例如：

![](images/Figure_6.10.png)

**图 6.10：均方误差代价函数**

这个函数被称为均方误差（MSE）[5]。它使用二次误差来提供一个数值，表示预测值与真实值相差多少。使用任意秩的张量来实现 MSE 的一种方式如下：

```
template <typename T, int _RANK>
T mse(const Eigen::Tensor<T, _RANK> &PRED, const Eigen::Tensor<T, _RANK> &TRUE) {
auto diff = TRUE - PRED;
auto pow = diff.pow(2);
T sum = ((Eigen::Tensor<T, 0>)(pow.sum()))(0);
T result = sum / PRED.size();
return result;
}
```

让我们把它应用到 H0 或 H1 上，看看哪一个对 H(X) 的近似更好：

```
int main(int, char**)
{
int seed = 1234;
std::mt19937 rng(seed);

auto synthetic_generator = [&rng](int size, float range, float a, float b, float noise) {
Eigen::Tensor<float, 2> X(1, size);
X = X.random() * range;
Eigen::Tensor<float, 2> Y(1, size);
Y.setConstant(b);

std::normal_distribution<float> normal_distro(0, noise);
auto random_gen = [&rng, &normal_distro, a](float interceptor, float x) {
return interceptor + normal_distro(rng) + x*a;
};
Y = Y.binaryExpr(X, random_gen);
return std::make_pair(X, Y);
};

// 生成 30 个样本，范围 0 <= X < 10，a = 2，b = 3，噪声标准差 = 2
auto [X, Y] = synthetic_generator(30, 10.f, 2.f, 3.f, 2.f);

Eigen::Tensor<float, 2> H0 = X.unaryExpr([](float x) {return -1.f*x + 4.f;});
Eigen::Tensor<float, 2> H1 = X.unaryExpr([](float x) {return 1.5f*x + 1.f;});

float cost_h0 = mse(H0, Y);
float cost_h1 = mse(H1, Y);

std::cout << "Cost(Y, H0): " << cost_h0 << std::endl;
std::cout << "Cost(Y, H1): " << cost_h1 << std::endl;

return 0;
}
```

一旦运行，这段代码输出：

![](images/Figure_6.11.png)

**图 6.11：计算 H0 和 H1 的代价**

MSE 只是代价函数的一种类型。更概括地说，代价函数衡量在给定某些数据时，使用一个函数近似的代价 [3]。在上面的例子中，使用 H0 的代价大于使用 H1 的代价。因此，如果我们必须在两者间做决定，最理性的做法是选择 H1。这就是本书中我们将看到的机器学习算法背后的基本思想。大多数时候，我们都会试图找出如何寻找能最小化代价函数的函数近似。

### 一个启发性的例子

让我们再看一遍前面的例子。到目前为止，通过使用 MSE，我们已经发现 H1 比 H0 是更好的近似。如果我们把 H0 和 H1 画出来会怎样？

![](images/Figure_6.12.png)

**图 6.12：绘制 H0、H1 和 H(X)**

确实，H1 看起来比 H0 更适合拟合数据。然而，如果把它与 H(X) 比较，我们可能会意识到 H1 很可能并不是我们数据的最佳近似。事实上，我们数据的最佳近似是 H(X)，但 H(X) 仍然未知。问题依然存在：我们如何找到 H(X)？

真正用来解决这类问题、并将神经网络拟合到数据的算法，称为反向传播（BP）。BP 将在 *第 10 章，编写反向传播算法* 中介绍。暂时为了获得一些直观认识，让我们使用一种简单但高效的方法来拟合二维线性数据 [4]：

1. 首先，让我们找到数据的中心 C = (Cx, Cy)：

![](images/Figure_6.13.png)

**图 6.13：找到数据的中心**

1. 其次，放一条经过 C 的随机直线 S(X)：

![](images/Figure_6.14.png)

**图 6.14：我们对 S(X) 的初始猜测**

1. 最后，转动这条直线，以很小的步长（例如 0.01）增加斜率。每一步，我们都记录下最佳结果对应的 (a, b)：

![](images/Figure_6.15.png)

**图 6.15：第 3 步——转动 S(X)**

1. 最后，返回最佳配置 (a, b)：

我们如何判断一个配置是否优于前一个配置？只需选择代价最小的那个即可。请看以下代码：

```
int main(int, char**)
{
auto [X, Y] = synthetic_generator(30, 10.f, 2.f, 3.f, 2.f);

float Cx = ((Eigen::Tensor<float, 0>)(X.mean()))(0);
float Cy = ((Eigen::Tensor<float, 0>)(Y.mean()))(0);
float best_cost = std::numeric_limits<float>::max();
const float step = 0.01;
float a = -4;
float best_a = a;

auto S = [&a, &Cx, &Cy](float x) {
return a * (x - Cx) + Cy;
};

int epochs = 0;

for (; a < 4; a += step) {
Eigen::Tensor<float, 2> pred = X.unaryExpr(S);
float cost = mse(pred, Y);
if (cost < best_cost) {
best_cost = cost;
best_a = a;
}
epochs++;
}

const float best_b = Cy - best_a*Cx;

std::cout << "Best configuration is (a, b) = (" << best_a << ", " << best_b << ")" 
<< " with cost " << best_cost << "\n";

std::cout << "Took " << epochs << " epochs.\n";

return 0;
}
```

在这个例子中，(X,Y) 对由以下函数合成生成：

```
auto synthetic_generator = [&rng](int size, float range, float a, float b, float noise) {

Eigen::Tensor<float, 2> X(1, size);
X = X.random() * range;

Eigen::Tensor<float, 2> Y(1, size);
Y.setConstant(b);

std::normal_distribution<float> normal_distro(0, noise);

auto random_gen = [&rng, &normal_distro, a](float interceptor, float x) {
return interceptor + normal_distro(rng) + x*a;
};

Y = Y.binaryExpr(X, random_gen);

return std::make_pair(X, Y);

};
```

运行这段代码，我们可以发现该数据的最佳配置为：

![](images/Figure_6.16.png)

**图 6.16：代价函数输出**

现在我们可以绘制数据、未知函数 H(X) 以及找到的近似 S(X)：

![](images/Figure_6.17.png)

**图 6.17：为 H(X) 寻找最佳近似**

该图显示，最终解 S(X) 实际上在某种程度上的确近似了未知函数 H(X)。这个简单算法 [6] 阐明了任何深度学习算法的关键点：

1. 寻找最佳函数近似的过程通常是一种迭代的、试错的方法。

2. 对良好近似的搜索，可以归结为代价函数最小化的过程（在我们的例子中，我们使用了 MSE 代价函数）。

3. 搜索的质量取决于离散步长的选择（在我们的例子中是 0.01）。

值得注意的是，这个简单过程使用了一种非常贪婪的方法，遍历了搜索空间中 800 种可能状态里的每一个。对于更复杂的场景，这种贪婪方法在计算上是不可行的。所幸，我们可以使用一种更便捷、基于梯度启发式（gradient heuristic）的策略，如下文所述。

### 使用梯度最小化代价函数

为了获得更多直观认识，让我们绘制前例中找到的 MSE 代价：

![](images/Figure_6.18.png)

**图 6.18：绘制代价曲线**

由于我们寻找的是最小代价，我们感兴趣的是找到这张图上的最小点。我们之前的（朴素且贪婪的）算法所做的，基本上是计算这张图上的每一个值，然后返回最小的那个。尽管这种方法在我们的简单例子中有效，但要把它广泛地应用到任何真实的多维问题上，代价都太高了。换句话说，我们需要找到更好的替代方案。

再看一下这张图，非常清楚的是，我们可以利用曲线的斜率来决定算法应该朝哪个方向走向代价最小值。例如，在第一步，a 为 -4。我们可以计算两点之间的斜率：在 -4 处的 a 与在 (-4 + 0.01) 处的 a：

![](images/Figure_6.19.png)

**图 6.19：在 a = -4 处求梯度**

这条曲线的斜率由下式给出：

![](images/Figure_6.20.png)

**图 6.20：在 a = -4 处计算梯度**

既然我们知道如何计算梯度，就可以用它来做决策：如果 *grad*（梯度）为正，为了走向最小点，我们必须把参数 *a* 向左移动；如果斜率为负，我们必须把参数 a 向右移动。换句话说，如果斜率为负，我们就应该增大 *a*。但是增大多少呢？更好的选择是利用斜率本身来进行这次参数更新：

![](images/Figure_6.21.png)

**图 6.21：参数更新规则**

如果我们一遍又一遍地重复这个过程，在某个时刻，以下一种或多种情形将会发生：

- 代价为零或过小
- 斜率（slope）为零或过小
- 步数过多

于是，一旦我们检测到上述停止条件中至少之一，就可以停止算法。下面这段代码演示了这个算法：

```
int main(int, char**)
{

auto [X, Y] = synthetic_generator(30, 10.f, 2.f, 3.f, 2.f);
float Cx = ((Eigen::Tensor<float, 0>)(X.mean()))(0);
float Cy = ((Eigen::Tensor<float, 0>)(Y.mean()))(0);

auto cost_calc = [&Cx, &Cy](float a, auto X, auto Y) {
auto S = [&a, &Cx, &Cy](float x) {
return a * (x - Cx) + Cy;
};
Eigen::Tensor<float, 2> pred = X.unaryExpr(S);
return mse(pred, Y);
};

float a = -4.f;
const float step = 0.01f;

float best_a = a;
float best_cost = std::numeric_limits<float>::max();

const int MAX_EPOCHS = 20;
int epoch = 0;

while (epoch++ < MAX_EPOCHS) {

float cost_init = cost_calc(a, X, Y);

if (cost_init < best_cost) {
best_cost = cost_init;
best_a = a;
}

// 代价过小则停止
if (cost_init < 5.f) break;

a += step;
float cost_end = cost_calc(a + step, X, Y);

float grad = (cost_end - cost_init) / step;
std::cout << "epoch:\t" << epoch << "\ta:\t" << a << "\tMSE:\t" << cost_init << "\tgrad:\t" << grad << "\n";

// 梯度过小则停止
if (abs(grad) < 10e-5) break;

a = a - step * grad;

}

const float b = Cy - best_a*Cx;

std::cout << "Best configuration is (a, b) = (" << best_a << ", " << b << ")" 
<< " with cost " << best_cost << "\n";

return 0;
}
```

预期输出如下：

![](images/Figure_6.22.png)

**图 6.22：使用梯度寻找近似**

查看这段日志，我们可以注意到代价（MSE）在前几个轮次中持续下降。我们可以用一张图来验证这种行为：

![](images/Figure_6.23.png)

**图 6.23：算法收敛**

红色箭头标示了算法在前 8 个轮次中如何收敛。很容易看出，实际上算法确实如我们梯度概念所暗示的那样，走向了全局最小值。还要注意，与之前那个朴素算法扫描全部搜索空间所需的 800 次迭代不同，这个基于梯度的算法 [3] 在不到几十个轮次内就找到了解。

这个例子非常有启发性。它阐明了本书后面将要涵盖的训练算法中更重要的各个方面。现在，让我们看看其他有用的代价函数。

## 介绍其他代价函数

到目前为止，我们一直使用 MSE 来计算函数的代价。确实，MSE 是深度学习中、尤其是回归问题中最常用的代价函数之一。然而，还有其他代价函数有时更贴合手头的数据。一些例子 [7]：

- 回归问题：
平均绝对误差（Mean absolute error）
余弦相似度（Cosine similarity）
双曲对数余弦（Hyperbolic log cosine）
Huber 损失（Huber loss）
- 分类问题：
二元交叉熵（Binary cross entropy）
类别交叉熵（Categorical cross entropy）
稀疏类别交叉熵（Sparse categorical cross entropy）

我们将在接下来的几节中讨论其中一些函数。

### 平均绝对误差

尽管平均绝对误差（MAE）对很广范围的问题都很有效，但它有两个主要问题：

- 对预测值与真实值之间差异的惩罚不是线性的而是二次的。结果，离群点和带噪声的输入会对最终值造成巨大影响。
- MSE 给出的值不易解释。例如，如果 PRED 的单位以米来度量，MSE 给出的值就是以米²为单位的。

MAE [8] 是一个解决这些问题的代价函数：

![](images/Figure_6.24.png)

**图 6.24：MAE 公式**

MAE 公式与 MSE 公式非常相似。基本区别在于我们用绝对值而不是平方来计算损失。结果，当 PRED 等于 REAL 时，MAE 在形式上不可微，这使得这个代价函数不太适合用在基于微分的算法中。不过，狂野的预测或离群点不会像在 MSE 中那样强烈地影响最终结果。

我们可以这样编写 MAE：

```
template <typename T, int _RANK>
auto mae(const Eigen::Tensor<T, _RANK> &PRED, const Eigen::Tensor<T, _RANK> &TRUE) {
auto diff = TRUE - PRED;
auto loss = diff.abs();
T sum = ((Eigen::Tensor<T, 0>)(loss.sum()))(0);
T result = sum / PRED.size();
return result;
}
```

MAE 的一个优点是它的可解释性：它给出一个与预测值相同单位的值。例如，如果 MAE 是 50，且预测值以米为单位，我们就能推断模型误差为 ± 50 米。

### 双曲对数余弦

双曲对数余弦代价函数 [9]，简称 LOGCOSH，与 MAE 和 MSE 相似。像 MAE 一样，它提供一个与预测值相同单位的值（提供良好的可解释性），并以线性方式惩罚错误预测。然而，像 MSE 一样，LOGCOSH 在 *PRED = REAL* 的邻域内是可微的。

请看 LOGCOSH 公式：

![](images/Figure_6.25.png)

**图 6.25：算法收敛**

我们可以这样实现 LOGCOSH：

```
template <typename T, int _RANK>
auto logcosh(const Eigen::Tensor<T, _RANK> &PRED, const Eigen::Tensor<T, _RANK> &TRUE) {
auto diff = TRUE - PRED;
auto cosh = diff.unaryExpr([](T val){return std::cosh(val);});
auto loss = cosh.log();
T sum = ((Eigen::Tensor<T, 0>)(loss.sum()))(0);
T result = sum / PRED.size();
return result;
}
```

请看下面的 LOGCOSH 图：

![](images/Figure_6.26.png)

**图 6.26：LOGCOSH 函数图**

#### 用于分类问题的代价函数

诸如 MSE、MAE 和 LOGCOSH 这样的代价函数，在模型输出是实数时有用。在我们的例子中，直线斜率 a 可以取任意实数。在这样的情况下，我们把任务称为回归问题。

正如本章开头所讨论的，机器学习中还存在其他类型的任务。分类问题是一类非常常见的任务，其中系统必须决定为某个特定输入分配哪个（或哪些）标签。例如，考虑下面的分类器：

![](images/Figure_6.27.png)

**图 6.27：算法收敛**

在这个例子中，分类器必须在 3 个候选项中决定图片中动物的物种：鸟（Bird）、猫（Cat）和狗（Dog）。

这里的要点是，与回归问题不同，分类器的输出是一组离散的、通常无序的、有限的标签集合。因此，一般而言，我们不能使用之前的某个代价函数（如 MSE 或 LOGCOSH）来直接评估一个分类器。为了计算分类器的代价，我们使用专为这一任务设计的函数。其中两个——二元交叉熵和类别交叉熵——将在后面讨论。

### 二元交叉熵

二元分类器是一种特殊的分类器，只在两个标签之间做选择。例如：

![](images/Figure_6.28.png)

**图 6.28：一个检测猫的分类器**

给分类器输出建模的一种方式是：给一个标签赋 0（零），给另一个标签赋 1（一）。如果遵循这个标准，我们就可以使用下面这个被称为二元交叉熵（BCE）的代价函数：

![](images/Figure_6.29.png)

**图 6.29：二元交叉熵公式**

这个函数有两 part（部分）。如果 *REAL*d 为 1，求和项基本就是：

![](images/Figure_6.30.png)

**图 6.30：REAL 为 1 时的 BCE 公式**

另一方面，如果 *REAL*d 为 0，这个 part 为零，求和项基本就是：

![](images/Figure_6.31.png)

**图 6.31：REAL 为 0 时的 BCE 公式**

BCE 需要注意的一点是，log(x) 只对 x > 0 有定义。因此，我们经常加上一个很小的因子，如：

![](images/Figure_6.32.png)

**图 6.32：使用 log() 时修复数值稳定性问题**

其中 `ε` 是一个很小的数，如 `1e-7`。下面的程序演示了 BCE 的用法：

```
template <typename T, int _RANK>
T bce(const Eigen::Tensor<T, _RANK> &PRED, const Eigen::Tensor<T, _RANK> &TRUE) {
auto COMP_TRUE = TRUE.constant(1.) - TRUE;
auto COMP_PRED = PRED.constant(1.) - PRED;
auto part1 = TRUE * (PRED + PRED.constant(1e-7)).log();
auto part2 = COMP_TRUE * (COMP_PRED + COMP_PRED.constant(1e-7)).log();
auto parts = part1 + part2;
float sum = ((Eigen::Tensor<T, 0>)(parts.sum()))(0);
float result = -sum / PRED.size();
return result;
}

int main(int, char**)
{

Eigen::Tensor<float, 2> TRUE(1, 10);
TRUE.setValues({
{1.f, 0.f, 1.f, 1.f, 0.f, 1.f, 1.f, 0.f, 1.f, 0.f}
});
Eigen::Tensor<float, 2> PRED(1, 10);
PRED.setValues({
{.59f, 0.12f, .9f, .77f, 0.f, .95f, 1.f, 0.22f, .55f, 0.123f}
});

std::cout << "TRUE: \n\n" << TRUE << "\n\n";
std::cout << "PRED: \n\n" << PRED << "\n\n";

std::cout << "BCE: \n\n" << bce(PRED, TRUE) << "\n\n";

return 0;
}
```

这段程序输出如下：

![](images/Figure_6.33.png)

**图 6.33：BCE 示例输出**

BCE 适用于结果只能取自两种可能之一的问题。对于多类问题，BCE 不再适用。在这种情况下，我们应该使用下一节介绍的代价函数。

### 类别交叉熵

之前，当我们介绍二元交叉熵时，我们用数字 0 或 1 来表示每个类。对于多标签的情况，也许有人会想到用同样的策略，例如用 0、1、2、3 来表示标签。然而，这不是个好主意，因为以这种方式给标签编索引会暗示它们之间存在某种顺序，而这很少是真的。

对于多类分类问题，我们通常用独热编码（one-hot encoding）来表示输出。请看下面的例子：

![](images/Figure_6.34.png)

**图 6.34：使用独热编码**

换句话说，我们的预测是大小为 C 的数组，其中 C 是可能类别的数量。如果我们使用独热编码，就可以如下定义类别交叉熵（CCE）代价损失：

![](images/Figure_6.35.png)

**图 6.35：类别交叉熵公式**

要让这个公式成立，PREDd 必须遵循两条规则：

- 每个系数 *PRED*d*[i]* 满足 0 ≤ *PRED*d*[i]* ≤ 1
- *PRED*d 的所有系数之和必须为 1

这些规则意味着 *PRED*d 必须表现得像一个离散概率分布。在下一章，我们将学习如何使用 softmax 激活函数来保证 *PRED*d 确实拥有所有这些性质。

## 本章小结

在本章中，我们介绍了深度学习中最常用的代价函数。我们已经看到，代价函数通过让我们把模型拟合到数据，在机器学习中扮演着中心角色。我们也讨论了应用于设计训练模型所用算法的基础思想，例如梯度启发式、最小化、更新规则和停止条件。

在下一章，我们将学习什么是激活函数以及如何实现 ReLU 和 softmax 等激活函数。

## 练习

1. 在 *使用梯度最小化代价函数* 一节中的例子里，我们使用了 0.01 的步长来计算最小代价。如果我们改变这个步长会怎样？用不同的步长（如 0.1、1.0、0.001、0.00001 等）运行代码，并检查在收敛性和轮次数量方面的结果。

2. 在 *使用梯度最小化代价函数* 一节中的例子里，数据是用标准差为 2 的高斯误差合成的：

   1. `// 生成 30 个样本，范围 0 <= X < 10，a = 2，b = 3，噪声标准差 = 2`

   2. `auto [X, Y] = synthetic_generator(30, 10.f, 2.f, 3.f, 2.f);`

   如果数据中没有噪声会怎样？如果噪声太高，比如标准差为 5 或 10，会怎样？

3. 运行 *使用梯度最小化代价函数* 的例子，但不要使用 MSE，而是改用 MAE 和 LOGCOSH 代价函数。判断哪个代价函数在轮次数量上收敛更快。请解释原因。

## 参考文献

[1] Russell & Norvig, Artificial Intelligence, a Modern Approach, Prentice Hall, 2010.

[2] Mitchell, Machine Learning, McGraw-Hill, 1997.

[3] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[4] Duda at all, Pattern Classification, Wiley, 2000.

[5] Mean Squared Error (MSE), available at **https://www.britannica.com/science/mean-squared-error**

[6] Lemaréchal, Cauchy and the Gradient Method, 2012.

[7] Losses, available at **https://keras.io/api/losses/**

[8] Mean absolute error (MAE), available at **https://www.statisticshowto.com/absolute-error/**

[9] Saleh & Saleh, Statistical Properties of the log-cosh Loss Function

Used in Machine Learning, 2022.

[10] Binary Cross Entropy, available at **https://arize.com/blog-course/binary-cross-entropy-log-loss/**

[11] Understanding Categorical Cross-Entropy Loss, available at **https://gombru.github.io/2018/05/23/cross_entropy_loss/**

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者交流的会话：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 7 章　定义激活函数

## 引言

激活函数（activation function）是深度学习模型的基础构件，用于控制各层的输出。到目前为止，我们仅见过一种激活的例子，即 sigmoid 激活函数。然而，实际上还有许多其他类型的激活函数可用。在本章中，我们将介绍激活函数的相关要点，引入一些较为流行的类型，例如 ReLU 和 softmax。本章还会给出一个示例，展示如何使用 softmax 与类别交叉熵（categorical cross entropy）在 Iris 数据集上训练一个分类器。

## 本章结构

本章路线图如下：

- Sigmoid 激活
- Tanh 激活
- ReLU 激活
- Softmax 激活
- 使用链式法则计算梯度
- 示例：Iris 数据集分类

## 学习目标

阅读本章后，你将能够实现、设计并正确地使用现代前沿深度学习模型中使用的那些激活函数。你将学习如何使用 softmax 使你的网络输出一个离散的概率分布，这是分类器非常期望拥有的性质。

## Sigmoid 激活

Sigmoid 是我们在本书中到目前为止一直使用的激活函数。事实上，这一模型是文献中最早被发现、用于最古老的人工神经网络示例 [1] 的激活模型之一。

Sigmoid 的主要特征如下：

- 可微：该函数在任意输入下都可微。这一点很重要，因为它使我们可以在基于梯度的算法（例如反向传播）中使用该函数。
- 有界：Sigmoid 的上界为 1，下界为 0。这使得该函数几乎完美地适用于二分类问题。
- S 形：Sigmoid 的图像具有其标志性的 S 形。这一形状使得基于梯度的算法往往能够快速收敛。当然，这只有在输入远离上饱和度区或下饱和度区时才会发生。

检验一个函数是否可微的一种简单方法是查看它的图像。可微函数的图像是平滑的，Sigmoid 就是这种情况：

![](images/Figure_7.1.png)

**图 7.1：Sigmoid 激活函数的图像**

有多种方式可以表述该函数。例如：

![eq](images/eq1.jpg)

或者，常用的形式：

![eq](images/eq2.jpg)

出于数值稳定性的考虑，我们将在实现 sigmoid 时优先使用最后这种公式：

```
#define SIGMOID_THRESHOLD 45

Template <typename T>
T sigmoid(T z)
{
T result;
if (z >= T(SIGMOID_THRESHOLD)) result = 1.;
else if (z <= - T(SIGMOID_THRESHOLD)) result = 0.;
else result = T(1.) / (T(1.) + std::exp(-z));
return result;
}
```

现在，让我们来看它的导数。

### Sigmoid 的导数

在*第 9 章，编写梯度下降算法*中，我们将看到导数在训练深度学习模型中扮演着核心角色。就目前而言，我们可以把它们看作一个用于计算梯度的（导数）函数，类似于我们在上一章中所做的那样。

Sigmoid 的导数定义如下：

![eq](images/eq3.jpg)

Sigmoid 一个有趣的细节是，它的导数使用了函数自身来定义。

查看 Sigmoid 及其导数的图像，如下所示：

![](images/Figure_7.2.png)

**图 7.2：绘制 Sigmoid 及其导数**

Sigmoid 及其导数都是连续且平滑的，这两个性质对于迭代式算法非常重要。一个缺点是计算代价，因为需要调用 `exp()`。另一个缺点是饱和度区 z > 5 和 z < -5，这会导致算法收敛缓慢。

## Tanh 激活

Tanh 基于同名的三角函数 tanh [2]。观察 tanh 的图像，可以清楚地看到，这个激活函数与 sigmoid 函数非常相似：

![](images/Figure_7.3.png)

**图 7.3：绘制 tanh 与 sigmoid**

事实上，这两个函数之间存在如下关系：

![eq](images/eq4.jpg)

Sigmoid 和 tanh 最重要的区别在于，tanh 的区间为 [-1, 1]，而 sigmoid 的区间为 [0, 1]。

### Tanh 的导数

Tanh 的导数由以下公式给出：

![eq](images/eq5.jpg)

与 sigmoid 类似，tanh 的导数也是使用 *tanh(z)* 来定义的。

Tanh 和 sigmoid 都非常有用，并且在现代深度学习模型中仍在使用。然而，这些函数的计算代价一直是一个反复出现的问题。此外，这些函数具有较长的饱和度区，常常使模型的训练变得缓慢。事实上，sigmoid 和 tanh 中的这些问题，正是引入 ReLU（下一节要讨论的激活函数）的动机所在。

## ReLU 激活

ReLU [3] 是一个简单但强大的激活函数。它由以下公式给出：

![eq](images/eq6.jpg)

ReLU 在算力消耗方面是一个计算代价很低的函数。此外，它在正半轴没有饱和度区，该部分呈线性变化。事实上，ReLU 在深度学习的早期阶段就获得了极高的人气。尽管如此，这个函数有两个重要的缺点：

- 不可微：严格来说，当输入为零时，该函数不可微。我们通常通过在原点处将导数定义为 0 来规避这个问题。
- 无上界：该函数没有上界。因此，至少对于分类问题而言，它不适合用作输出层的激活函数。

在实践中，除非我们讨论某些特定的应用，否则 ReLU 仅用于内部层。然而，以这种方式使用时，ReLU 比 sigmoid 或 tanh 激活提供更快的收敛速度。

### ReLU 的导数

出于我们的实际目的，ReLU 的导数定义如下：

![eq](images/eq7.jpg)

绘制这个导数可以清楚地看出，它在原点处不连续：

![](images/Figure_7.4.png)

**图 7.4：绘制 ReLU 及其导数**

ReLU 克服了 sigmoid 和 tanh 在饱和度方面的局限，是内部层最常用的激活函数。ReLU 的一个问题在于负输入时的平坦区。对于每一个值 x < 0，ReLU(x) 的结果都为零。平坦曲线的梯度为零，这会导致一个"死亡神经元"。针对这个问题，人们提出了 ReLU 的多种变体 [4]，例如 Leaky ReLU、ELU 和 SELU。

## Softmax 激活

在*第 6 章，通过最小化代价函数学习*中，我们讨论了将一张图像分类为三种类型之一：猫、狗或鸟的任务：

![](images/Figure_7.5.png)

**图 7.5：将图像分类为猫、鸟或狗**

我们可以将该系统设计为一个函数：

![](images/Figure_7.6.png)

**图 7.6：将分类器建模为一个离散概率函数。**

在封闭世界假设下，上述概率之和必须为 1。当然，每个概率 *p* 都必须满足 0 ≤ *p* ≤ 1。这意味着 `f(image)` 充当了一个离散概率函数。问题是：我们如何控制层的输出，才能使上述两个条件都得到满足？在深度学习中，我们可以使用 softmax 来实现这一点。

这是 softmax [5] 的公式：

![eq](images/eq8.jpg)

注意 *Z* 是一个包含 *k* 个值的数组。Softmax 的第 *i* 个系数由 *Z*i 的指数与所有 *k* 个系数 *Z*j 的指数之和相除得到。

为了厘清思路，让我们尝试一个例子：

![](images/Figure_7.7.png)

**图 7.7：Softmax 示例**

确实，0.0132 + 0.2654 + 0.7214 之和为 1，这满足前述要求之一。另一项要求指出，每个值必须大于等于 0 且小于等于 1，这一点显然已经被给出的各值所满足。

尽管这个公式是正确的，但 softmax 却很少按此计算。相反，我们使用以下公式：

![eq](images/eq9.jpg)

注意，最后的这个 softmax 公式是通过将分子和分母同时乘以 *e*-m 得到的：

![eq](images/eq10.jpg)

使用后一种公式的原因是，前一种公式在数值上并不稳定。由于 *exp(x)* 即使对于很小的 x 值也会溢出，因此在应用指数运算之前，有必要先对 Z 的值进行归一化。请查看以下实现：

```
Eigen::Tensor<float, 1> softmax(const Eigen::Tensor<float, 1> &z)
{
const Eigen::Tensor<float, 0> m = z.maximum();
auto normalized = z - z.constant(m(0));
auto expo = normalized.exp();
const Eigen::Tensor<float, 0> expo_sums = expo.sum();
Eigen::Tensor<float, 1> result = expo / expo.constant(expo_sums(0));

return result;
}
```

我们可以这样检验这个函数：

```
int main(int, char **)
{
Eigen::Tensor<float, 2> input(8, 3);
input.setValues({
{0.1, 1., -2.},{10., 2., 5.},{5., -5., 0.},{2., 3., 2.},
{100., 1000., -500.},{3., 3., 3.},{-1, 1., -1.},{-11., -0.2, -.1}
});

const int batch_size = input.dimension(0);
const int output_size = input.dimension(1);

Eigen::array<Eigen::Index, 2> extent = {1, output_size};
Eigen::array<int, 1> reshape_dim({output_size});
for (int i = 0; i < batch_size; i++) {
Eigen::array<Eigen::Index, 2> offset = {i, 0};
Eigen::Tensor<float, 1> row = input.slice(offset, extent).reshape(reshape_dim);

Eigen::Tensor<float, 1> output = softmax(row);
std::cout << "softmax([" << row << "]): [" << output << "]\n";
}

return 0;
}
```

该代码输出：

![](images/Figure_7.8.png)

**图 7.8：运行 softmax 示例**

为单维张量实现 softmax 相当简单。一般来说，我们会用一个函数来处理表示单维输入批量的多维输入。例如，考虑以下输入：

![](images/Figure_7.9.png)

**图 7.9：示例中的张量输入**

这个单一的 2 阶张量 8x3 与我们在前一个示例中使用的张量是同一个。正如我们在*第 1 章，深度学习编程入门*中所讨论的，为了尽量利用底层的计算资源，我们更倾向于一次性处理这样的张量，而不是使用循环。

不过，要这样做，需要进行一些操作。首先，必须为每个输入计算最大值：

![](images/Figure_7.10.png)

**图 7.10：为每一行寻找最大值**

注意，这个最大值操作必须沿着第一个轴滚动。现在，我们可以将最大值数组广播（broadcast）到与输入张量相同的维度：

![](images/Figure_7.11.png)

**图 7.11：广播最大值数组**

一旦两个张量具有相同的维度，我们就可以计算它们之间的差值，从而相应地归一化每个系数。我们可以在以下代码中看到这些思路的实际运用：

```
Eigen::Tensor<float, 2> softmax_2D(const Eigen::Tensor<float, 2> &z)
{

auto dimensions = z.dimensions();

int batch_size = dimensions.at(0);
int instances_size = dimensions.at(1);

// 为每个样本计算最大值。
// 注意，该操作会减少 1 个维度
Eigen::array<int, 1> depth_dim({1});
auto z_max = z.maximum(depth_dim);

// 将最大值数组转换为 2 阶张量
Eigen::array<int, 2> reshape_dim({batch_size, 1});
auto max_reshaped = z_max.reshape(reshape_dim);

// 广播最大值
Eigen::array<int, 2> bcast({1, instances_size});
auto max_values = max_reshaped.broadcast(bcast);

// 对输入进行归一化
auto normalized = z - max_values;

// 计算 softmax
auto expo = normalized.exp();
auto expo_sums = expo.sum(depth_dim);
auto sums_reshaped = expo_sums.reshape(reshape_dim);
auto sums = sums_reshaped.broadcast(bcast);
Eigen::Tensor<float, 2> result = expo / sums;

return result;
}
```

最后，我们可以比较这两个版本：

```
auto output_2D = softmax_2D(input);
std::cout << "\noutput_2D:\n" << output_2D << "\n\n";
```

从而得到：

![](images/Figure_7.12.png)

**图 7.12：运行 softmax 的向量化版本**

这里最值得注意的是，softmax 实际上就像一个离散概率分布一样运作：

- 每个系数的值都在区间 [0, 1] 内
- 系数之和为 1

特别是，这一性质在我们将 softmax 与类别交叉熵代价函数结合使用来解决分类问题时尤为重要。Softmax 与类别交叉熵的用法正是本章末尾示例所涉及的场景。

### Softmax 的导数

一般而言，激活函数是逐系数的运算。在逐系数的激活函数中，每个输出系数的输出仅依赖于对应的输入系数。Sigmoid、ReLU、tanh 以及许多其他激活函数都属于这种情况。正如我们目前所看到的，softmax 并不属于这种情况。

在 softmax 中，每个系数都依赖于所有输入值的系数。因此，每个系数对于每个索引都有一个非零导数，这可以通过以下公式求得：

![eq](images/eq11.jpg)

其中 *S*(*Z*)i 是 *Z*i 的 softmax 值，δ(*i, j*) 是克罗内克 δ（Kronecker delta）函数：

![eq](images/eq12.jpg)

如果我们把这个函数应用到每一对 (*i, j*) 上，就会得到如下的非对角雅可比矩阵：

![eq](images/eq13.jpg)

在一维情况下，实现这个导数相对简单。首先，可以使用矩阵乘积来得到一个 *S*i*S*j 的平方矩阵：

![](images/Figure_7.13.png)

**图 7.13：计算 softmax 的雅可比矩阵——第 1 部分**

然后，我们可以使用 *S* 系数定义一个对角矩阵，并从该矩阵中减去之前的张量：

![](images/Figure_7.14.png)

**图 7.14：计算 softmax 的雅可比矩阵——第 2 部分**

这最后一个矩阵就是 softmax 相对于其输入的雅可比矩阵。在实践中，我们以批量的方式计算这个雅可比矩阵，方式与我们之前计算 softmax 输出相同。这种方法将在本章末尾稍后讨论。

## 使用链式法则计算梯度

在看到 softmax 在一个更有趣的示例中运作之前，有一件相当重要的事情需要讨论：如何计算复合函数的梯度。

正如你已经知道的，上一节介绍的 softmax 导数等导数，被基于梯度的算法用来从数据中训练模型。这些算法使用更新规则来迭代地更新模型权重：

![eq](images/eq14.jpg)

其中 *grad* 由输出代价相对于权重的梯度给出：

![eq](images/eq15.jpg)

自机器学习早期以来，一个核心问题就是：我们如何为复杂模型计算梯度？这可以通过链式法则来解决，如下文所述。

### 寻找权重的梯度

让我们从 softmax 的导数开始。雅可比矩阵的每个系数表示 softmax 函数相对于 *Z* 的每个系数的斜率。然而，我们知道 *Z* 是另一个函数的结果。例如，使用 softmax 的全连接层的输出 *Out* 由下式给出：

![eq](images/eq16.jpg)

上一节的雅可比矩阵提供的是关于 *Z* 的偏导数：

![eq](images/eq17.jpg)

然而，由于我们的目标是更新 *W* 的系数，我们感兴趣的是找到关于权重矩阵 *W* 的梯度。换句话说，我们感兴趣的是找到：

![eq](images/eq18.jpg)

要解决这个问题，可以使用一种称为链式法则 [6] 的方法，它允许我们求复合函数的导数。例如，假设一个复合函数 *A*(*x*) = *B*(*C*(*x*))，我们可以使用以下规则求出 *A* 关于 *x* 的导数：

![eq](images/eq19.jpg)

将此规则应用到我们的问题上，我们得到：

![eq](images/eq20.jpg)

由于我们知道：

![eq](images/eq21.jpg)

该公式于是变为：

![eq](images/eq22.jpg)

最后，我们可以找到代价函数相对于权重的梯度如下：

![eq](images/eq23.jpg)

如果你仔细观察，你可能会注意到，我们已经拥有获得该梯度所需的全部要素：

![](images/Figure_7.15.png)

**图 7.15：输出代价梯度的各个组成部分**

换句话说，要计算权重的梯度，我们只需要知道：

- 代价函数的梯度
- 激活函数的梯度
- 输入

我们将在接下来的示例中实际看到这一计算过程。

## 示例：Iris 数据集分类

我们将以本书到目前为止所有已介绍概念（层、代价函数、激活函数和梯度）的一个示例来结束本章。我们将使用著名的 Iris 数据集 [7] 来训练一个模型，将样本分类为三个类别之一：setosa、versicolor 或 virginica。

### Iris 数据集

Iris 长期以来都是一个在机器学习中非常流行的数据集。该数据集仅包含一小串 150 条记录，每条记录由五个字段组成：

- 萼片长度（Sepal length）：表示花萼长度的以 cm 为单位的数值
- 萼片宽度（Sepal width）：表示花萼宽度的以 cm 为单位的数值
- 花瓣长度（Petal length）：表示花瓣长度的以 cm 为单位的数值
- 花瓣宽度（Petal width）：表示花瓣宽度的以 cm 为单位的数值
- 类别（Class）：以下值之一：setosa、versicolor 或 virginica

在诸如此类的分类任务中，通常前几个字段被称为特征，最后一个字段被称为类别标签。

数据以逗号分隔值（CSV）格式提供。在本书的 GitHub 仓库中，你可以找到本示例使用的代码。在那里，你可以找到一个工具性的 Lambda（lambda）函数：

```
auto load_iris_dataset = [](std::string file_path, bool shuffle = true, float split_percentage = .8)
```

这个 Lambda 在给定本地文件路径（你需要自行下载该文件）的情况下加载数据集：

```
auto [training_X_ds, training_Y_ds, test_X_ds, test_Y_ds] = load_iris_dataset("data/iris.csv", false);
```

一旦被调用，该函数会返回四个张量：

```
training_X_ds：大小为 (120, 4) 的张量，包含 120 条记录的特征。
training_Y_ds：大小为 (120, 3) 的张量，包含 training_X_ds 中相同 120 条记录的独热编码标签。
test_X_ds：格式与 training_X_ds 类似，包含剩余 30 条记录的特征。
test_Y_ds：格式与 training_Y_ds 类似，包含剩余 30 条记录的独热编码标签。
```

标签的编码方式如下：

- Setosa => [1, 0, 0]
- Versicolor => [0, 1, 0]
- Virginica => [0, 0, 1]

这些张量将在接下来的步骤中使用。特别地，`training_X_ds` 和 `training_Y_ds` 将用于训练我们的模型。

### 定义模型

该模型由一个使用 softmax 激活函数的单层全连接层组成。我们将在训练中使用类别交叉熵：

```
Softmax<2> activation;
Dense layer(initial_weights, &activation);
CategoricalCrossEntropy<2> loss_function;
```

在这个示例中，我们将进行一次非常简单的模型训练。简而言之，该过程由一个仅包含 3 个步骤的循环组成：前向步骤、反向步骤和模型更新。这 3 个步骤将连续执行，直到算法达到某个停止条件为止。

### 前向传播

前向传播非常简单，只包含计算 `given training_X_ds` 的输出（即预测值）：

```
1. // Obtaining the output for the training dataset
1. `auto`` output = ``layer.forward(training_X_ds);`
```

由于 `layer` 是全连接层，这一行实际执行的是：

![eq](images/eq24.jpg)

### 计算梯度

代价相对于输出的梯度由代价函数的导数给出：

```
1. // Calculating the derivative of the cost with respect to the output
1. `auto`` dcost_doutput = loss_``function.derivative(training_Y_ds, output);`
```

这一行实际做的是计算：

![eq](images/eq25.jpg)

一旦我们找到了代价梯度，就可以将其输入到层中，以执行权重梯度的计算：

```
1. // calculating layer gradients
1. `layer.backward(dcost_doutput);`
```

这一行执行以下计算：

![eq](images/eq26.jpg)

权重梯度被存放在层内部。它们将在下一步中被层使用。

> **注：** 这里使用类的决定纯粹是一个软件工程层面的决定，它根本不是模型的要求。我们通常更倾向于使用类和有状态的对象来保持代码整洁。如果你愿意，完全可以使用纯函数来进行计算。

### 更新模型

一旦层计算出了权重梯度，就到了更新的时候。更新使用前面已知的更新规则进行。在该规则中，有一个学习率用来调节更新的强度：

```
1. // In this step, the internal
1. `layer.update_state(learning_rate);`
```

这一步执行更新规则：

![eq](images/eq27.jpg)

其中 *grad* 是在上一步中获得的。

这里我们使用 η = 0.1 作为学习率。关于如何设置一个好的超参数（例如学习率），存在一些争议。最常见（并且大概也是最佳）的做法是，用不同的学习率多次运行模型训练，然后选择结果最好的那个。

### 寻找停止时机

在这个示例中，我们将训练循环运行一千次：

```
const int MAX_EPOCHS = 1000;
int epoch = 0;
while (epoch++ < MAX_EPOCHS)
{
//...
}
```

> **注：** 我们可以改进代码以加入更复杂的停止条件。例如，当代价或代价梯度过低时，我们可以停止循环。

### 评估结果

在每一轮循环结束时，我们使用训练数据和验证数据评估模型的性能：

```
auto val_output = layer.predict(test_X_ds);
float val_loss = loss_function.evaluate(test_Y_ds, val_output);
float training_acc = accuracy(training_Y_ds, output);
float validation_acc = accuracy(test_Y_ds, val_output);
```

这里，我们使用两个评价指标来衡量模型性能：用于训练模型的同一个代价函数，以及一个称为准确率的评价指标。准确率是一个非常简单的、广为人知的评价指标，它给出正确预测的百分比。

模型在验证数据上的性能，就像是模型在生产环境中实际使用时的真实性能的估计器。事实上，仅在训练数据上评估模型性能是一种方法学上的错误。

> **注：** 评价指标以及训练模型的准则（包括常见的陷阱）将在本书的下一部分讨论。

### 整合所有部分

将所有片段拼接起来，循环看起来像下面这样：

```
int main(int, char **)
{

srand((unsigned int) time(0));

auto [training_X_ds, training_Y_ds, test_X_ds, test_Y_ds] = load_iris_dataset("data/iris.csv", true);

auto init_weights = [](int rows, int cols, float range) {
Eigen::Tensor<float, 2> result(rows, cols);
result = result.random() * result.constant(range) - result.constant(range / 2.);
return result;
};

auto initial_weights = init_weights(4, 3, 0.1);

Softmax<2> activation;
Dense layer(initial_weights, &activation);

CategoricalCrossEntropy<2> loss_function;

const int MAX_EPOCHS = 1000;
const float learning_rate = 0.1;
int epoch = 0;
while (epoch++ < MAX_EPOCHS)
{

// 获取训练数据集的输出
auto output = layer.forward(training_X_ds);

// 计算代价相对于输出的导数
auto dcost_doutput = loss_function.derivative(training_Y_ds, output);

// 计算层的梯度
layer.backward(dcost_doutput);

// 在这一步中，更新内部状态
layer.update_state(learning_rate);

// 评估训练损失
float loss = loss_function.evaluate(training_Y_ds, output);

if (epoch == 1 || epoch % 50 == 0) {

// 评估验证损失
auto val_output = layer.predict(test_X_ds);
float val_loss = loss_function.evaluate(test_Y_ds, val_output);

float training_acc = accuracy(training_Y_ds, output);
float validation_acc = accuracy(test_Y_ds, val_output);

std::cout << "epoch:\t" <<  epoch
<< "\tloss:\t" << loss << "\tacc:\t" << training_acc
<< "\tval_loss:\t" << val_loss << "\tval_acc:\t" << validation_acc << "\n";
}

}

return 0;
}
```

运行这一训练会得到如下输出：

![](images/Figure_7.16.png)

**图 7.16：运行示例**

> **注：** 由于随机性，每次训练得到的输出都会略有不同。

如果我们绘制这些评价指标，会发现一张如下所示的图表：

![](images/Figure_7.17.png)

**图 7.17：绘制训练性能**

这张图表的形状在模型训练中非常常见。通常，代价从顶部开始，在最初的几个轮次中下降得最多。在某个时刻，代价开始渐近地下降。准确率通常具有相反的表现，从低位开始并不断上升，直到在某个水平趋于饱和。

训练模型的实际问题，包括使用反向传播算法，将在后续章节中讨论。这里最重要的点是理解如何使用迄今为止所看到的各个组件，来搭建一个简单但富有启发性的训练流程。

## 本章小结

在本章中，我们学习了最流行的激活函数。我们学习了它们的导数，理解了如何使用它们来计算权重梯度。我们还学习了如何使用 softmax 使一层像离散概率分布一样运作。为了准确理解为什么这一性质如此重要，我们引入了一个使用 Iris 数据集训练模型的示例。

在下一章中，我们将通过讨论池化层（这是现代 CNN 架构中一个必不可少的组件）来完成关于深度学习组件的旅程。

## 练习

1. 考虑以下最大-最小归一化：

![](images/Figure_7.18.png)

**图 7.18：最大-最小归一化**

在将数据输入训练循环之前，将这种归一化应用于 Iris 数据集。这种归一化在质量和时间收敛性方面如何影响训练？

```
在我们的示例中，我们使用 softmax 作为激活函数，使用类别交叉熵作为代价函数：
Softmax<2> activation;
Dense layer(initial_weights, &activation);
CategoricalCrossEntropy<2> loss_function;
```

将这两个函数替换为 sigmoid 和 MSE，如下所示：

```
Sigmoid<2> activation;
Dense layer(initial_weights, &activation);
MSE<2> loss_function;
```

使用这些新函数运行训练并查看结果，将它们与使用 softmax 和类别交叉熵所得的结果进行比较。

## 参考文献

[1] Haykin, Neural Networks: A Comprehensive Foundation, Prentice Hall, 1999.

[2] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[3] Aggarwal, Neural Networks and Deep Learning, Springer, 2018.

[4] Dabal Pedamonti, Comparison of non-linear activation functions for deep neural networks on

MNIST classification task, 2018.

[5] Bishop, Pattern Recognition and Machine Learning, Springer, 2006.

[6] The chain rule, available at **https://web.mit.edu/wwmath/calculus/differentiation/chain.html**

[7] Iris dataset, avaialble at **https://archive.ics.uci.edu/dataset/53/iris**


# 第 8 章　使用池化层

## 引言

本章介绍池化层（pooling layers），它是卷积神经网络架构中不可或缺的组成部分。池化层通过应用某种汇总统计量（如最大值或均值）来缩减输入张量的大小。本章将对其加以描述并实现它们，涵盖最流行的类型：2D 最大池化（max pooling）与 2D 平均池化（average pooling）。

## 本章结构

以下是本章的路线图：

- 介绍池化层
- 实现池化层
- 使用池化层的优缺点

## 学习目标

读完本章后，你将能够理解如何实现并使用 2D 池化层。此外，你还将理解在卷积神经网络中使用这一组件的优点与缺点。

## 介绍池化层

在典型场景下，一个卷积神经网络由一层或多层卷积层组成，其后紧跟一种称为池化层的特殊层。请看下面的例子：

![](images/Figure_8.1.png)

**图 8.1：CNN 网络的一个片段**

这种由"输入—卷积—池化"组成的序列是一种非常常见的策略 [1]，在我们定义具有海量输入的更复杂网络时尤为有用。在某种意义上，池化层像卷积一样，通过滑过输入层来工作。但是，与卷积不同的是，池化层没有可训练的权重系数。

请看下面的例子，其中将一个 3×3 的最大池化层以步幅 2 应用于一个 *7×7* 的输入网格，从而生成一个 *3×3* 的输出：

![](images/Figure_8.2.png)

**图 8.2：2D 最大池化示例**

顾名思义，最大池化使用最大值来计算输出。下面的公式给出了池化层的尺寸：

![](images/Figure_8.3.png)

**图 8.3：计算池化层的输出维度**

一般来说，`pool_rows` 等于 `pool_cols`。让我们在下一节讨论的示例中看看如何使用这些公式。

## 实现池化层

池化层可以像卷积一样实现。不过，在这里我们可以使用 Eigen 的工具函数 `extract_image_patches`，它能使我们的工作更轻松。请查看下面的示例：

```
template <typename T>
const Eigen::Tensor<T, 2> pooling(const Eigen::Tensor<T, 2> &X, int pool_size, int strides = 1) {

// 将输入重塑为 4 维形状（depth、rows、columns、batch）
Eigen::array<Eigen::DenseIndex, 4> reshaped_dims{{1, X.dimension(0), X.dimension(1), 1}};
auto reshaped = X.reshape(reshaped_dims);

// 获取图像块
Eigen::Tensor<T, 5> patches = reshaped.extract_image_patches(pool_size, pool_size, strides, strides, Eigen::PADDING_VALID);

// 获取每个图像块的最大值
Eigen::array<Eigen::DenseIndex, 2> dims({1, 2});
auto max_patches = patches.maximum(dims);

// 重塑回 2 维尺寸。注意 extract_image_patches 会遍历每一行/列
// 因此，左侧和底部末端会自动进行填充
int pre_rows = X.dimension(0) / strides;
int pre_cols = X.dimension(1) / strides;
Eigen::array<Eigen::DenseIndex, 2> pre_dims{{pre_rows, pre_cols}};
auto pre = max_patches.reshape(pre_dims);

int rows = (X.dimension(0) - pool_size) / strides + 1;
int cols = (X.dimension(1) - pool_size) / strides + 1;

Eigen::array<Eigen::DenseIndex, 2> offsets = {0, 0};
Eigen::array<Eigen::DenseIndex, 2> extents = {rows, cols};
Eigen::Tensor<T, 2> result = pre.slice(offsets, extents);

return result;
}

int main(int, char**)
{

Eigen::Tensor<float, 2> input(6, 8);
input.setValues({
{ 0.f,  1.f,  2.f,  3.f,  4.f,  5.f,  6.f,  7.f},
{ 8.f,  9.f, 10.f, 11.f, 12.f, 13.f, 14.f, 15.f},
{16.f, 17.f, 18.f, 19.f, 20.f, 21.f, 22.f, 23.f},
{24.f, 25.f, 26.f, 27.f, 28.f, 29.f, 30.f, 31.f},
{32.f, 33.f, 34.f, 35.f, 36.f, 37.f, 38.f, 39.f},
{40.f, 41.f, 42.f, 43.f, 44.f, 45.f, 46.f, 47.f}
});

auto res_strides_1 = pooling(input, 2);
std::cout << "res_strides_1: \n\n" << res_strides_1 << "\n\n";

auto res_strides_2 = pooling(input, 2, 2);
std::cout << "res_strides_2: \n\n" << res_strides_2 << "\n\n";

return 0;
}
```

这段代码使用了 `maximum()`，它是 Eigen Tensor API 中内置的归约器（reducer）之一。该归约器沿着指定的轴计算最大值：

```
Eigen::array<Eigen::DenseIndex, 2> dims({1, 2});
auto max_patches = patches.maximum(dims);
```

一旦执行，这段代码会生成如下输出：

![](images/Figure_8.4.png)

**图 8.4：使用 2D 最大池化**

另一个常见的池化例子是 2D 平均池化 [3]。我们可以修改前面的示例，只需将下面这一行改为：

```
auto max_patches = patches.maximum(dims);
```

改为：

```
auto max_patches = patches.mean(dims);
```

做出这一修改后，重新构建并运行代码会得出如下输出：

![](images/Figure_8.5.png)

**图 8.5：使用 2D 平均池化**

2D 平均池化的工作方式与 2D 最大池化非常相似：

![](images/Figure_8.6.png)

**图 8.6：使用 2D 平均池化示例**

尽管池化层常见于现代深度学习架构中，但使用这一组件并不总是有益的。下一节将介绍在我们的模型中使用池化层的优点与缺点。

## 使用池化层的优缺点

池化层在 CNN 中扮演着重要的角色。我们使用池化层的两个主要原因是 [1][2]：

- 局部平移不变性（Local translation invariance）：当我们使用池化时，微小的局部平移不会影响（或影响会减弱）输出。这使得网络对噪声和局部变化更具鲁棒性。
- 计算效率（Computational efficiency）：池化通常会缩减其输出的大小。这使得下一层执行更少的计算。

然而，有时池化也会带来一些缺点，例如 [1]：

- 丧失像素级精度（Loss of pixel-perfect accuracy）：由于池化使用某种统计运算来汇总邻域，某些信息损失是不可避免的。对于一个需要像素级精度的系统来说，池化会让目标更难实现。
- 序列到序列编码器（Sequence-to-sequence encoders）：池化会给诸如玻尔兹曼机（Boltzmann machines）和自编码器（autoencoders）这类自上而下的架构带来额外的困难。

同样重要的是要注意，池化层至少还包含两个需要设置的超参数：池化大小（pool size）和步幅（strides）。这些参数的值通常通过实验研究来确定。

在许多深度学习架构中常见的一种配置是使用等于步幅的池化大小。在这种配置下，池化大小为 2 或 3，使得输出比输入小 2 倍或 3 倍。

尽管存在一些理论和实践上的指导 [4]，但为这些参数找到最佳设置往往需要在试错过程中积累一定的直觉。

#### 最大池化层中的反向传播

请看下面的例子，其中将最大池化应用于一个 *6×5* 的输入矩阵：

![](images/Figure_8.7.png)

**图 8.7：将最大池化应用于 6×5 输入矩阵**

在这个例子中，池化大小和步幅均为 2。因此，该运算得到一个 *3×2* 的输出矩阵。注意，由于步幅的存在，首列被完全跳过。在这样的场景下，我们该如何求导数？

输出相对于输入的最大池化导数由一个与输入矩阵维度相同的稀疏矩阵组成。这个矩阵几乎完全由零填充，在每一个与局部最大值位置重合的地方为 1。例如，前例中这一导数表示如下：

![](images/Figure_8.8.png)

**图 8.8：输出相对于输入的最大池化导数**

这一导数的用途将在后续章节中变得清晰。

## 本章小结

在本章中，我们介绍了池化层。具体而言，我们涵盖了 2D 最大池化和 2D 平均池化层，并讨论了它们在卷积神经网络语境下的适用性。

本章结束了本书的第二部分。在下一章中，我们将开启第三部分，在那里我们将探讨使用迄今为止实现的组件来训练深度学习模型的细节。

## 练习

```
Consider the template function introduced in this chapter:
template <typename T>
const Eigen::Tensor<T, 2> pooling(const Eigen::Tensor<T, 2> &X, int pool_size, int strides = 1)
```

重新设计这个函数，以支持不同的垂直和水平步幅/池化大小。换句话说，允许使用不同的行步幅、列步幅、行池化大小和列池化大小。

## 参考文献

[1] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[2] Aggarwal, Neural Networks and Deep Learning, Springer, 2018.

[3] Jason Brownlee, A Gentle Introduction to Pooling Layers for Convolutional Neural Networks, 2019, available at **https://machinelearningmastery.com/pooling-layers-for-convolutional-neural-networks/**

[4] Boureau, A theoretical analysis of feature pooling in visual recognition, 2010, ACM.

加入本书的 Discord 社区

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者交流的活动：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 9 章　编码梯度下降算法

## 引言

本章开启了本书的第三部分《训练深度学习模型》。在这里，我们将介绍梯度下降（gradient descent）算法——最重要、或者也许是最重要的深度学习算法之一。在本章中，我们将重温梯度这一主题，介绍自动微分（automatic differentiation），一种自动计算梯度的技术。本章最后会有一个实践实验，使用梯度下降和卷积来训练一个小型网络。

## 本章结构

本章内容路线图如下：

- 梯度下降简介
- 重温梯度
- 实现梯度下降算法
- 卷积的梯度
- 使用自动微分

## 学习目标

本章是理解本书后续介绍的更复杂算法的基础。通过阅读本章，你将能够实现梯度下降算法，利用本书迄今所见的概念从数据中训练单层网络。你将理解如何计算卷积层的梯度，以及如何使用它来更新卷积核。最后，你将了解如何使用 Eigen 实现自动微分。

## 梯度下降简介

假设你正在度假，花些时间在一座小山上徒步。一切都很美好，突然一阵浓雾笼罩了此地。你对雾感到担忧，决定在山的底部与你的朋友们会合。你不知道他们的确切位置，只知道他们在山的最低点。请参考下图：

![](images/Figure_9.1.png)

**图 9.1：下山寻找朋友的比喻**

由于大雾，你看不了太远。你决定查看附近最陡的下坡方向，希望能找到你的朋友们。保持这一策略，经过一段时间和一些运气，你终于到达了山脚，见到了你的朋友们。

![](images/Figure_9.2.png)

**图 9.2：在代价函数表面上的搜索**

这个假想场景与训练机器学习模型的任务非常相似。在代价表面（cost surface）上搜索，就像下山寻找朋友。训练算法导航的是一个多维的代价表面，而不是一座小山，如图 9.2 所示。斜坡等价于梯度，决策过程也是一样的：朝着最大的下坡方向移动，寻找表面的最低点。实现这一搜索的算法就称为梯度下降。

## 重温梯度

梯度是函数的斜率。在给定点上计算函数梯度的运算称为偏导数（partial derivative）。我们使用一种特殊记号来表示偏导数。例如：

![eq](images/eq110.jpg)

这种记号并不意味着除法或分数。在这种情况下，![eq](images/eq28.jpg) 表示函数 *F* 对变量 *x* 的偏导数。函数可以有多个偏导数。例如，如下函数：

![eq](images/eq31.jpg)

它有两个偏导数，即 ![eq](images/eq41.jpg) 和 ![eq](images/eq52.jpg)。

仅仅使用记号并不能提示如何求导数。查阅一本微积分教材 [1]，我们可以找到一些求导法则，例如：

| Derivative of constant（常数导数） | ![eq](images/eq111.jpg) |
|---|---|
| Derivative of linear（线性函数导数） | ![eq](images/eq2.png) |
| Derivative of quadratic（二次函数导数） | ![eq](images/eq32.jpg) |
| Derivative of cubic（三次函数导数） | ![eq](images/eq42.jpg) |
| Derivative of sum（求和的导数） | ![eq](images/eq51.jpg) |
| Chain rule（链式法则） | ![eq](images/eq62.jpg) |

**表 9.1：常用求导法则**

运用这些法则，我们可以求得 ![eq](images/eq61.jpg) 如下：

![eq](images/eq7.png)

类似地，我们可以求得 ![eq](images/eq81.jpg)：

![eq](images/eq91.jpg)

> **注：函数的导数本身也是函数。**

始终值得记住梯度真正的含义：曲面的斜率。下图描绘了这一点：

![](images/Figure_9.3.png)

**图 9.3：在 x = 2、y = 3 处的曲面与梯度**

最后一张图说明 *F(x,y)* 表示三维空间中的一个曲面。曲面 *F(a, b)* 上的每个点 (a, b) 都有两个斜率 ![eq](images/eq101.jpg) 和 ![eq](images/eq11.png)。该图说明，二者分别表示在点 (a, b) 处沿 x 轴和 y 轴方向的曲面斜率。

对于我们从事机器学习而言，这些斜率之所以重要，是因为梯度下降在训练循环中用它们来更新参数。关于如何计算导数的详细讨论超出了本书的范围。

> **注：我们建议读者查阅《Practical Mathematics for AI and Deep Learning》——Tamoghna 与 Shravan，BPB，2022——以复习或进一步了解这一主题。**

在现实世界的问题中，*F* 通常不是只定义在 x、y 两个变量上，而是通常定义在 100、1000 或更多个变量上。当然，在如此多维的情形下不可能绘制出函数曲面。然而，尽管我们不再能可视化该曲面，梯度方法的工作方式依然类似。

## 实现梯度下降算法

尽管使用求导法则来计算偏导数存在挑战，梯度下降算法本身却非常直白。我们可以用如下伪代码 [2] 来描述它的行为：

梯度下降（W, X, T, η, C, EPOCHS）：

开始：

对 EPOCHS 中的每一轮：

Y = forward(X)

∇W = backward(Y, T, C)

W = W - η ∇W

结束

其中：

- W 是可训练参数
- ∇W 是 W 的梯度
- X 是输入集合
- T 是期望输出的集合
- EPOCHS 是算法运行的最大次数
- η 是学习率
- C 是代价函数

梯度下降的目标是找到使代价函数 *C* 给出的值最小化的参数 *W*。换句话说，算法寻找使 *C(X; W)* 取得最小值的 *W* 值。在此语境下，参数 *W* 通常称为可训练参数（trainable parameters）。为了找到 *W* 的最优值，梯度下降采用如下策略，通过梯度持续更新 *W*：

![eq](images/eq121.jpg)

在此方程中，η 是一个称为学习率的数值标量，用于控制参数更新。

> **注：学习率 η 并不是模型参数。实际上，η 是训练算法的参数。像 η 这样的参数称为超参数（hyperparameters）。**

通常，前向步骤和更新步骤是算法中最简单、计算消耗最低的部分。因此，大部分处理时间都用于梯度的计算。

下一节将通过一次富有启发性的实践实验，使用卷积来演示梯度下降的实现。

### 将卷积核拟合到数据

在 *第 4 章《实现卷积》（Implementing Convolutions）* 中，我们学习了如何使用 Sobel 卷积核检测图像中的边缘，如下所示：

![](images/Figure_9.4.png)

**图 9.4：使用卷积检测边缘**

如果我们用梯度下降来执行反向操作会怎样呢？也就是说，给定一幅图像及其边缘，我们如何估计卷积核？下一节将展示具体做法。

#### 加载图像数据集

这个实验由对一组图像应用一个已知卷积核来生成合成数据集组成。接下来，我们使用原始数据集和合成数据集来训练一个新的卷积核。我们的目标是评估训练重建出原始卷积核的能力。因此，在最后，我们比较这两个卷积核，以评估它们是否相似。

以下代码从指定文件夹加载图像，生成一对 (*X*, *T*)，其中 *T* 是对 *X* 应用 Sobel 滤波器进行卷积的结果：

```
#include <filesystem>
namespace fs = std::filesystem;

#include <opencv2/opencv.hpp>
#include <opencv2/core/eigen.hpp>

cv::Mat resize_image(const cv::Mat &image, int target_rows, int target_cols)
{
const int image_rows = image.rows;
const int image_cols = image.cols;

int new_rows = 0;
int new_cols = 0;

if (image_rows > image_cols) {
new_rows = target_rows;
new_cols = image_cols * target_rows / image_rows;
} else {
new_cols = target_cols;
new_rows = image_rows * target_cols / image_cols;
}
cv::Mat resized;
resize(image, resized, cv::Size(new_cols, new_rows), cv::INTER_LINEAR);

cv::Mat result = cv::Mat::zeros(cv::Size(target_cols, target_rows), CV_8UC1);

resized.copyTo(result(cv::Rect((target_cols - new_cols)/2, (target_rows - new_rows)/2, resized.cols, resized.rows)));

return result;
}

auto load_dataset(const std::string data_folder, const Eigen::Tensor<float, 2> &Gen, const Eigen::Index image_size) {

std::vector<std::string> files;

for (const auto & entry : fs::directory_iterator(data_folder)) {
files.push_back(data_folder + entry.path().c_str());
}

Eigen::Tensor<float, 3> X(files.size(), image_size, image_size);
Eigen::Tensor<float, 3> T(files.size(), image_size, image_size);

const Eigen::array<Eigen::Index, 3> extent = {1, image_size, image_size};

Eigen::array<std::pair<int, int>, 3> padding;
padding[0] = std::make_pair(1, 1);
padding[1] = std::make_pair(1, 1);
padding[2] = std::make_pair(0, 0);

for (unsigned int i = 0; i < files.size(); ++i) {
const auto & file = files[i];
cv::Mat image = cv::imread(file, cv::IMREAD_GRAYSCALE);
cv::Mat formatted_image = resize_image(image, image_size, image_size);
cv::Mat frame32f;
formatted_image.convertTo(frame32f, CV_32F);
frame32f /= 255.f;

Eigen::Tensor<float, 3> eigen_frame(image_size, image_size, 1);
cv::cv2eigen(frame32f, eigen_frame);

Eigen::Tensor<float, 3> convolved(image_size, image_size, 1);
Eigen::array<int, 2> dims({0, 1});
convolved = eigen_frame.pad(padding).convolve(Gen, dims);

Eigen::array<Eigen::Index, 3> offset = {i, 0, 0};
Eigen::array<Eigen::Index, 3> new_dim({image_size, image_size, 1});
X.slice(offset, extent) = eigen_frame.reshape(extent);
T.slice(offset, extent) = convolved.reshape(extent);

}

return std::make_tuple(X, T);

};注意：我们仅使用 OpenCV 来加载和显示图像。OpenCV 是一个免费的开源库，包含用于图像处理的计算机视觉算法和 IO 例程。你可以从源码或使用二进制发行版（如开发包）下载并安装 OpenCV。
```

*T* 的每个元素都是一幅图像与 Sobel 卷积核卷积的结果，如图 9.5 所示：

```
Eigen::Tensor<float, 3> convolved(image_size, image_size, 1);
Eigen::array<int, 2> dims({0, 1});
convolved = eigen_frame.pad(padding).convolve(Gen, dims);
```

![](images/Figure_9.5.png)

**图 9.5：用于生成示例数据集的 Gx Sobel 卷积核**

注意，我们使用的是 SAME 卷积，以获得与张量 *X* 维度相同的张量 *T*，如图 9.6 所示：

```
Eigen::array<std::pair<int, int>, 3> padding;
padding[0] = std::make_pair(1, 1);
padding[1] = std::make_pair(1, 1);
padding[2] = std::make_pair(0, 0);
```

![](images/Figure_9.6.png)

**图 9.6：来自张量 X 的源图像与来自张量 T 的卷积图像**

一旦有了数据，就到了训练模型的时候。

#### 训练卷积核

我们的目标是使用梯度下降，将一个卷积核拟合到由 (*X*, *T*) 样本组成的数据集上。前向传播（forward pass）只包含输入与训练卷积核的一次卷积：

```
auto convolution2D = [](const Eigen::Tensor<float, 3> &input, const Eigen::Tensor<float, 2> &kernel)
{
Eigen::array<std::pair<int, int>, 3> padding;
padding[0] = std::make_pair(0, 0);
padding[1] = std::make_pair(1, 1);
padding[2] = std::make_pair(1, 1);

auto padded = input.pad(padding);
Eigen::array<int, 2> dims({1, 2});
Eigen::Tensor<float, 3> result  = padded.convolve(kernel, dims);
return result;
};

auto forward = [](const Eigen::Tensor<float, 3> &X, const Eigen::Tensor<float, 2> &kernel)
{
return convolution2D(X, kernel);
};
```

现在，我们可以使用一个合适的代价函数来计算输出代价。在本实验中，我们选择使用均方误差（mean squared error）代价：

```
auto MSE = [](const Eigen::Tensor<float, 3> &T, const Eigen::Tensor<float, 3> &Y)
{
auto diff = T - Y;
auto quadratic = diff * diff;
Eigen::Tensor<float, 0> sum = quadratic.sum();

float result = sum(0) / Y.size();
return result;
};
```

在得到代价之后，我们可以在反向步骤（backward pass）中计算卷积核的梯度：

```
auto BatchedConvolution = [](const Eigen::Tensor<float, 3> &A, const Eigen::Tensor<float, 3> &B)
{

// 为了得到一个 3x3 的输出，我们需要将填充设置为 1
// 3 = 2*pad_set + 320 - 320 + 1
const int pad_set = 1;
Eigen::array<std::pair<int, int>, 3> padding;
padding[0] = std::make_pair(0, 0);
padding[1] = std::make_pair(pad_set, pad_set);
padding[2] = std::make_pair(pad_set, pad_set);

const int batch_size = A.dimension(0);
const int dim1 = A.dimension(1);
const int dim2 = A.dimension(2);
Eigen::Tensor<float, 3> output(batch_size, dim1, dim2);

auto padded = A.pad(padding);
Eigen::array<int, 3> conv_dims({0, 1, 2});
output = padded.convolve(B, conv_dims);

return output;
};

auto backward = [](const Eigen::Tensor<float, 3> &X, Eigen::Tensor<float, 3> &T, Eigen::Tensor<float, 3> &Y)
{
auto DIFF = Y - T;
Eigen::Tensor<float, 3> batch = BatchedConvolution(X, DIFF);

Eigen::array<Eigen::Index, 2> two_dims{{batch.dimension(1), batch.dimension(2)}};
Eigen::Tensor<float, 2> result = batch.reshape(two_dims);
result = result * result.constant(2.f / X.size());

return result;
};
```

差值 `Y – T` 来源于 MSE 的导数。我们使用分批卷积（batched convolution），因为我们需要用张量 `DIFF` 中的 `batch_size` 个元素对张量 `X` 中的 `batch_size` 个元素进行卷积。注意 `X` 和 `DIFF` 都是 3 阶张量。

在计算完梯度之后，我们终于可以像下面这样更新卷积核：

```
auto update = grad * grad.constant(learning_rate);
kernel -= update;
```

我们可以调用这三个例程，在循环中实现梯度下降，如下所示：

```
Eigen::Tensor<float, 2> kernel(3, 3);
kernel = kernel.random();

const int MAX_EPOCHS = 5'000;
const double learning_rate = .1;
int epoch = 0;
while (epoch < MAX_EPOCHS)
{
auto output = forward(X, kernel);

auto grad = backward(X, T, output);

auto update = grad * grad.constant(learning_rate);
kernel -= update;

double loss = MSE(T, output);
std::cout << "epoch:\t" << epoch << "\tloss:\t" << loss << "\n";
epoch++;
}

std::cout << "\nGenerative kernel is:\n\n" << std::fixed << std::setprecision(2) << Sobel_Gx << "\n\n";
std::cout << "\nTrained kernel is:\n\n" << std::fixed << std::setprecision(2) << kernel << "\n\n";
```

运行这段代码会得到如下输出：

![](images/Figure_9.7.png)

**图 9.7：从数据中重建 Sobel 卷积核**

正如预期，得到的卷积核与原始 Sobel 卷积核相似。我们可以绘制随轮次变化的损失，以确认算法确实在工作：

![](images/Figure_9.8.png)

**图 9.8：训练损失曲线**

这种熟悉的形态很好地表明，算法正持续地将卷积核拟合向最小代价。然而，一万个轮次（epoch）是一段相当长的训练时间。我们可以思考如何通过多种方式来改进梯度下降，从而缩短这一时间。下一节将讨论这一点。

### 扩展梯度下降

我们可以把梯度下降看作一个平台，用以探索并扩展各种旨在获得更好、更快结果的方法。例如：

- 与其传入单一批量的图像，我们可以使用一个由较少数量图像组成的小批量（mini-batch）列表；
- 我们可以尝试不同的方式来更新可训练参数。例如，我们可以记住上一次的更新，并将其与当前更新结合，以获得更平滑、更快的搜索。实现这类逻辑的成分称为优化器（optimizers），例如 Momentum 和 RMSProp。
- 我们可以加入回调（callbacks）来执行异步任务，例如将可训练参数的中间副本保存到文件中。
- 我们可以使用并行计算，例如多线程或 GPU 编程，来缩短计算时间。
- 我们可以实现更复杂的逻辑来更早地停止训练。例如，我们可以检查损失在连续的若干轮次后是否不再下降。
- 我们可以使用一个由未用于拟合卷积核的数据填充的备选验证数据集，来检查模型性能。这有助于我们区分过拟合的模型与良好的模型。

这些改进中有许多将在后续章节中处理。在此之前，让我们先理解卷积核梯度是如何计算的。

## 卷积的梯度

回想一下如何计算简单的卷积，如下图所示：

![](images/Figure_9.9.png)

**图 9.9：计算一次卷积**

我们可以将卷积定义如下：

![eq](images/eq131.jpg)

在卷积中，每个输出系数都是卷积核与输入中相应区域之间点积（dot product）的结果。卷积核是一个可训练参数。因此，在梯度下降执行期间，我们需要计算卷积核梯度 ![eq](images/eq141.jpg)。

使用链式法则（chain rule），可以推导出如下方程给出了代价 *C* 对卷积核 *K* 的梯度 [5]：

![eq](images/eq151.jpg)

其中 *X* 是输入，![eq](images/eq161.jpg) 是代价对输出 *Y* 的梯度（有时称为上游梯度（upstream gradient））。

> **注：一个有趣（而且也非常合理）的事实是，卷积的梯度本身也是一次卷积。**

假设 ![eq](images/eq171.jpg) 为：

![](images/Figure_9.10.png)

**图 9.10：上游梯度**

卷积核梯度 ![eq](images/eq181.jpg) 通过下式求得：

![](images/Figure_9.11.png)

**图 9.11：计算卷积核梯度**

#### 下游梯度

在本书中到目前为止，我们使用链式法则来寻找可训练参数的梯度，例如卷积核 K 或全连接层中的权重 W。然而，在某些情况下，有必要计算对输入 X 的梯度，记为：

![eq](images/eq191.jpg)

其中 X 是层的输入。在此语境下，这一梯度称为下游梯度（downstream gradient）。在卷积的情形下，下游梯度 ![eq](images/eq201.jpg) 由下式给出 [3]：

![eq](images/eq211.jpg)

其中（旋转后的卷积核）是卷积核 *K* 顺时针旋转 *180* 度后的结果 [4]：

![](images/Figure_9.12.png)

**图 9.12：将卷积核旋转 180 度**

除了旋转卷积核之外，梯度计算还使用一个填充值来适配 *X* 的最终尺寸：

![](images/Figure_9.13.png)

**图 9.13：计算下游梯度**

以下代码演示了 ![eq](images/eq221.jpg) 和 ![eq](images/eq231.jpg) 的计算：

```
#include <iostream>

#include <unsupported/Eigen/CXX11/Tensor>

auto convolution2D = [](const Eigen::Tensor<float, 2> &input, const Eigen::Tensor<float, 2> &kernel, int pad = 0)
{

if (pad > 0) {

Eigen::array<std::pair<int, int>, 2> padding;
padding[0] = std::make_pair(pad, pad);
padding[1] = std::make_pair(pad, pad);
auto padded = input.pad(padding);

Eigen::array<int, 2> dims({0, 1});
Eigen::Tensor<float, 2> result  = padded.convolve(kernel, dims);
return result;

} else {

Eigen::array<int, 2> dims({0, 1});
Eigen::Tensor<float, 2> result  = input.convolve(kernel, dims);
return result;
}

};

auto rotate180 = [](const Eigen::Tensor<float, 2> &tensor){
Eigen::array<bool, 2> reverse({true, true});
Eigen::Tensor<float, 2> result = tensor.reverse(reverse);
return result;
};

int main(int, char**) {

Eigen::Tensor<float, 2> X(6, 5);
X.setValues({
{1, 0, -1, 1, 1},
{5, 2, 1, -1, -3},
{1, 3, 1, -1, 3},
{2, 2, 2, 2, 3},
{3, -3, 1, 3, -1},
{2, -1, 2, -2, 1}
});

Eigen::Tensor<float, 2> dC_dO(4, 3);
dC_dO.setValues({
{2., 2., 2.},
{2., 2., 2.},
{2., 2., 2.},
{2., 2., 2.}
});

auto dC_dK = convolution2D(X, dC_dO);

std::cout << "dC_dK:\n" << dC_dK << "\n";

Eigen::Tensor<float, 2> kernel(3, 3);
kernel.setValues({
{1, 0, -2 },
{2, 1, -2},
{-3, -2, 3}
});

auto kernel_180 = rotate180(kernel);

std::cout << "\nkernel_180:\n" << kernel_180 << "\n";

auto dC_dX = convolution2D(dC_dO, kernel_180, 2);

std::cout << "\ndC_dX:\n" << dC_dX << "\n";

return 0;
}
```

这个程序生成如下输出：

![](images/Figure_9.14.png)

**图 9.14：运行卷积梯度示例**

在下一章介绍反向传播（backpropagation）算法时，我们将使用下游梯度来把误差传播（error propagation）到网络的各层。

## 使用自动微分

在上一节中，我们学习了如何使用一个由链式法则推导出的公式来计算卷积的梯度。的确，对函数求导并不总是容易且直观的。幸运的是，像 Eigen 这样的现代库提供了自动微分（AD）特性，来帮助我们实现任何需要导数的代码。

让我们从实现本章开头所引入函数的偏导数开始：

![eq](images/eq241.jpg)

运用已知的微积分法则，可以求得如下偏导数：

![eq](images/eq251.jpg)

以及，

![eq](images/eq261.jpg)

使用这两个公式，我们可以求得给定点处 ![eq](images/eq271.jpg) 和 ![eq](images/eq281.jpg) 的值。

例如，若 *x = 2* 且 *y = 3*，我们可以求得如下值：

![eq](images/eq29.jpg)

计算 ![eq](images/eq30.jpg) 和 ![eq](images/eq311.jpg) 的值并不算太难。然而，事先求得 ![eq](images/eq32.png) 和 ![eq](images/eq33.jpg) 的公式并不总是简单的。事实上，深度学习系统中发现的许多缺陷都源于梯度计算中的错误。这正是自动微分背后的动机，它是 Eigen 等现代代数库提供的一项特性。

### Eigen 中的自动微分

使用 `Eigen::AutoDiff` [6] 头文件，即使我们不知道相应公式，也可以计算诸如（对 x 和 y 的偏导数）这样的导数。为此，第一步是将 *F(x, y)* 定义为一个模板函数：

```
template<typename T>
T F(const T& x, const T& y)
{
T result = x*x + 3*x*y + 4*y*y*y;
return result;
}
```

现在，与平常不同，我们不能再传入 float 值来调用 F(x, y)，而是需要使用一种特殊的 Eigen 类型 `Eigen::AutoDiffScalar` 来传入 X 和 Y：

```
int main(int, char **)
{

Eigen::AutoDiffScalar<Eigen::Vector2f> X;
Eigen::AutoDiffScalar<Eigen::Vector2f> Y;

X.derivatives() = Eigen::Vector2f::Unit(2, 0);
X.value() = 2;

Y.derivatives() = Eigen::Vector2f::Unit(2, 1);
Y.value() = 3.;

auto Z = F(X, Y);

std::cout << "Z: " << Z << "\n\n";
std::cout << "derivatives:\n" << Z.derivatives() << "\n";

return 0;
}
```

Z 也是一个 `Eigen::AutoDiffScalar`，其中包含 F(X,Y) 的输出以及 F 对 X 和 Y 的导数值：

![](images/Figure_9.15.png)

**图 9.15：简单自动微分示例**

这个简单的例子表明，我们不需要自己计算 F(x,y) 的导数。Eigen 可以在底层（under the hood）使用 AD 自动求出它们。让我们看看 AD 在更复杂情形下的工作方式。

#### 在卷积上使用自动微分

假设我们有如下函数：

```
template <typename T>
T custom_function(const Eigen::Tensor<T, 2> &X, const Eigen::Tensor<T, 2> &K)
{
Eigen::array<int, 2> dims({0, 1});
auto conv = X.convolve(K, dims);
Eigen::Tensor<T, 2> output = conv * conv;
auto loss = output.sum();
T result = ((Eigen::Tensor<T, 0>)loss)(0);
return result;
};
```

注意，我们再次将这个函数定义为了模板。根据前一个例子，我们知道必须把值作为 `Eigen::AutoDiffScalar` 传入。由于 X 和 K 是张量，要做的第一件事是把常规的 float 型 Eigen 张量转换过来：

```
auto convert = [](const Eigen::Tensor<float, 2> &tensor, int offset, int size)
{
const int rows = tensor.dimension(0);
const int cols = tensor.dimension(1);

Eigen::Tensor<AutoDiff_T, 2> result(rows, cols);

for (int i = 0; i < rows; ++i)
{
for (int j = 0; j < cols; ++j)
{
int index = i * cols + j;
result(i, j).derivatives() = Eigen::VectorXf::Unit(size, offset + index);
result(i, j).value() = tensor(i, j);
}
}

return result;
};
```

顾名思义，`convert` 使用类型 `Eigen::AutoDiffScalar<Eigen::VectorXf>` 生成原始张量的一个副本。我们可以如下调用函数 `custom_function`：

```
#include <unsupported/Eigen/CXX11/Tensor>
#include <unsupported/Eigen/AutoDiff>

typedef typename Eigen::AutoDiffScalar<Eigen::VectorXf> AutoDiff_T;
int main(int, char **)
{

Eigen::Tensor<float, 2> x_in(6, 5);
x_in.setValues({{1, 0, -1, 1, 1},
{5, 2, 1, -1, -3},
{1, 3, 1, -1, 3},
{2, 2, 2, 2, 3},
{3, -3, 1, 3, -1},
{2, -1, 2, -2, 1}});

Eigen::Tensor<float, 2> k_in(3, 3);
k_in.setValues({{1, 0, -2},
{2, 1, -2},
{-3, -2, 3}});

Eigen::Tensor<AutoDiff_T, 2> X = convert(x_in, 0, x_in.size() + k_in.size());
Eigen::Tensor<AutoDiff_T, 2> K = convert(k_in, x_in.size(), x_in.size() + k_in.size());

auto LOSS = custom_function(X, K);

auto [dY_dX, dY_dK] = gradients(LOSS, X, K);

std::cout << "X:\n"
<< X << "\n\n";
std::cout << "K:\n"
<< K << "\n\n";
std::cout << "LOSS:\n"
<< LOSS << "\n\n";
std::cout << "dY_dX:\n"
<< dY_dX << "\n\n";
std::cout << "dY_dK:\n"
<< dY_dK << "\n\n";

return 0;
}
```

一旦 `custom_function` 返回了输出值，我们就可以使用如下函数来拆解梯度：

```
auto gradients(const AutoDiff_T &Y, const Eigen::Tensor<AutoDiff_T, 2> 
&X, const Eigen::Tensor<AutoDiff_T, 2> &K)
{

auto derivatives = Y.derivatives();

int index = 0;
Eigen::Tensor<float, 2> dY_dX(X.dimension(0), X.dimension(1));
for (int i = 0; i < X.dimension(0); ++i)
{
for (int j = 0; j < X.dimension(1); ++j)
{
float val = derivatives[index];
dY_dX(i, j) = val;
index++;
}
}

Eigen::Tensor<float, 2> dY_dK(K.dimension(0), K.dimension(1));
for (int i = 0; i < K.dimension(0); ++i)
{
for (int j = 0; j < K.dimension(1); ++j)
{
float val = derivatives[index];
dY_dK(i, j) = val;
index++;
}
}

return std::make_pair(dY_dX, dY_dK);
}
```

在这个例子中，我们同时获得了卷积核梯度和下游梯度。注意，视需要而定，也可以只计算其中之一。运行该程序会得到如下输出：

![](images/Figure_9.16.png)

**图 9.16：在卷积上使用自动微分**

自动微分是一项令人惊讶地简洁而强大的技术。借助 Eigen，人们可以在自己的项目中使用 AD，而无需安装任何专有或第三方依赖。

## 本章小结

本章展示了如何实现梯度下降——这一训练深度学习模型的基础算法。我们重温了梯度，学习了如何使用自动微分来自动获得偏导数。我们还讨论了如何获得卷积的梯度，以及如何计算对卷积核和输入的梯度。

在下一章中，我们将扩展此处讨论的梯度下降算法，以实现反向传播——用于训练具有任意层数网络的算法。

## 练习

1. 考虑如下高斯模糊（Gaussian blur）卷积核：

![](images/Figure_9.17.png)

**图 9.17：高斯模糊卷积核**

将此卷积核应用到一幅图像上，视觉结果是什么？在实践示例中用这个高斯卷积核替换 Sobel 卷积核，并评估其结果。

1. 再次考虑使用图像和 Sobel 滤波器来计算卷积核的例子。修改该示例以使用 Eigen::AutoDiff。

1. 在梯度下降中添加一个条件，当梯度小于定义的阈值 1e-7 时停止算法。

## 参考文献

[1] Tamoghna & Shravan, Practical Mathematics for AI and Deep Learning, BPB, 2022.

[2] Duda at all, Pattern Classification, Wiley, 2000.

[3] Pavithra Solai, Convolutions and Backpropagations, available at **https://pavisj.medium.com/convolutions-and-backpropagations-46026a8f5d2c**

[4] Backwards Pass for Convolution Layer, CS 4803 / 7643 Deep Learning, Georgia Institute of Technology, available at **https://sites.cc.gatech.edu/classes/AY2021/cs7643_spring/assets/L11_CNNs.pdf**

[5] Rukayat Sadiq, CNN BackPropagation, 2021, Carnegie Mellon University, available at **https://deeplearning.cs.cmu.edu/F21/document/recitation/Recitation5/CNN_Backprop_Recitation_5_F21.pdf**

[6] Patrick Peltzer, Johannes Lotz, Uwe Naumann, Eigen-AD: Algorithmic Differentiation of the Eigen Library, avaialble at **https://arxiv.org/abs/1911.12604**** **

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者交流的会话：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 10 章　编码反向传播算法

## 引言

本章介绍反向传播（backpropagation），即训练深度神经网络的主要算法。为了实现一个精简且类型无关（type-agnostic）的实现，本章采用矩阵表达式、结构体与微积分记号混合的方式来描述该算法。在讨论了算法的理论机制之后，我们将转入其实现，首先给出一个未经优化的版本，它可以从数据中准确地拟合出模型参数。随后，我们将讨论如何改进算法在时间（time）与空间（space）上的利用，以达成世界级的性能表现。

## 本章结构

以下是本章的路线图：

- 理解反向传播
- 理解如何训练多层模型
- 反向传播伪代码
- 实现反向传播的第一版
- 提升反向传播的处理性能

## 学习目标

本章将教会你如何使用反向传播编写算法来训练具有多个层的真实模型。你将理解导致算法收敛缓慢的主要瓶颈，并学会如何实现变通方案以获得高性能的执行效果。本章还会教你如何在多核上或使用 GPU 来执行张量计算。

## 理解反向传播

Eigen Tensor API、其他库以及深度学习框架能够通过自动微分（auto differentiation）[1] 自动计算复杂表达式的梯度。事实证明，定义并实现梯度并不总是轻而易举的事。因此，深度学习代码中的大多数 bug 都存在于梯度的计算环节。鉴于此，自动微分（autodiff）确实非常有价值，因为它降低了代码的开发与维护成本。那么，我们为什么还要学习反向传播呢？

*Andrej Karpathy* 是一位杰出的计算机科学家，曾担任特斯拉（Tesla）的人工智能总监以及斯坦福（Stanford）的教授，他撰写了一篇题为 *Yes you should understand backprop* [2]（《你确实应该理解反向传播》）的文章。在这篇文章中，*Karpathy* 主张深度学习开发者必须深入学习反向传播。

按照 *Karpathy* 的观点，反向传播是一种有漏洞的抽象（leaky abstraction），这意味着诸如梯度消失（vanishing gradients）、ReLU 死亡（dying ReLUs）和梯度爆炸（exploding gradients）之类的实际问题是无法回避的，开发者最终必须了解底层的计算细节才能修复它们。

本书假定你应当能够随心所欲地实现自己的算法。要做到这一点，你需要理解反向传播的工作原理。

## 理解如何训练多层模型

反向传播算法的核心在于计算每一个可训练模型参数的梯度。这一计算过程可以归纳为三个梯度的计算：

- 模型输出代价梯度
- 关于激活值的梯度
- 关于层输入的梯度

为了让内容不那么抽象，让我们以下面的四层网络为例：

![](images/Figure_10.1.png)

**图 10.1：四层网络**

假设每一层都有各自的激活函数 `Act(Z)`，我们可以通过拆分步骤来描述这个网络，如下所示：

![](images/Figure_10.2.png)

**图 10.2：前向传播计算**

这张图描述了用于计算前向步骤（forward pass）的计算流。类似地，我们可以描述反向计算过程中梯度的流动，如下所示：

![](images/Figure_10.3.png)

**图 10.3：反向传播中梯度的计算**

> **注：**正如我们在**第 9 章，编码梯度下降算法**中所解释的那样，![eq](images/eq112.jpg) 表示梯度。需要注意，这一记法并不等同于 ∂C 除以 ∂Y。实际上，![eq](images/eq210.jpg) 表示的是函数 C 关于变量 Y 的偏导数。

每一次网络训练的目标都是计算关于权重的梯度。对于我们这个特定的网络而言，这些梯度是 ![eq](images/eq34.jpg) 和 ![eq](images/eq43.jpg)，如下所示：

![](images/Figure_10.4.png)

**图 10.4：权重梯度**

一旦求得 ![eq](images/eq53.jpg) 和 ![eq](images/eq63.jpg)，下一步就是使用更新规则（update rule）来更新权重：

![eq](images/eq71.jpg)

因此，我们的工作本质上就是计算权重梯度 ![eq](images/eq8.png)。接下来让我们看看如何求得这些梯度。

### 计算权重梯度

再次查看 *图 10.3*，我们会发现每一层梯度的计算都遵循某种模式：

![](images/Figure_10.5.png)

**图 10.5：层梯度计算**

梯度 ![eq](images/eq92.jpg) 被称为误差传播（error propagation）。对于最后一层，![eq](images/eq102.jpg) 可以直接由代价函数的导数得到：

![](images/Figure_10.6.png)

**图 10.6：代价梯度**

对于网络中靠后的其他层，还有另外两个梯度发挥着相同的作用：

![](images/Figure_10.7.png)

**图 10.7：误差传播**

考虑到 *L* 指代第 *L* 层，这些梯度可以像往常一样使用链式法则（chain rule）计算：

![eq](images/eq113.jpg)

因此，为了求得 ![eq](images/eq122.jpg)，必须先求得 ![eq](images/eq132.jpg)。利用链式法则，我们可以推导出如下公式：

![eq](images/eq142.jpg)

其中 ![eq](images/eq152.jpg) 由第 *L* 层特定的激活函数得到。最后，第 *L* 层的梯度

![eq](images/eq162.jpg)

可简单地表示为：

![eq](images/eq172.jpg)

注意，对于第一层，![eq](images/eq182.jpg)，也就是输入值。

> **注：**计算 ![eq](images/eq192.jpg) 是反向传播中的关键点。

再次查看前面的公式，显然，一旦我们求得了 ![eq](images/eq202.jpg)，也就能轻松地求出 ![eq](images/eq212.jpg) 和 ![eq](images/eq222.jpg)。

即便拥有多年经验，也难免会被微积分记法、下标索引和公式搞得晕头转向。接下来的小节将通过引入矩阵形式的记法，为这个问题带来一些启发。

### 将公式写成矩阵形式

让我们首先考虑单个训练样本（training instance）（*X*, *T*）的传播方程。通过统计单元（unit）数量：

![](images/Figure_10.8.png)

**图 10.8：统计单元**

我们可以将 *X* 定义为大小为 10 的输入向量：

![eq](images/eq232.jpg)

并将 *T* 定义为大小为 3 的期望输出向量：

![eq](images/eq242.jpg)

*Z0* 由输入 X 与第一层权重 W0 的矩阵乘积给出：

![eq](images/eq252.jpg)

其中维度为 (10 × 8)。因此，*Z0* 是一个大小为 8 的向量：

![eq](images/eq262.jpg)

*Y0* 是将激活函数作用于 *Z0* 的结果：

![eq](images/eq272.jpg)

这一操作产生一个同样大小的向量：

![eq](images/eq282.jpg)

至此便完成了第 0 层的前向计算。查看网络可知，第 1 层权重的维度为 (8 × 5)，第 2 层权重的维度为 (5 × 3)。因此，我们可以使用相同的步骤求得 ![eq](images/eq291.jpg) 和 ![eq](images/eq301.jpg)：

![eq](images/eq312.jpg)

网络输出即最后一层的输出。随后，我们可以使用代价函数计算代价：

![eq](images/eq321.jpg)

其中 ![eq](images/eq331.jpg) 是一个代价函数，例如交叉熵损失（cross-entropy loss）或均方误差（MSE）。

> **注：**注意 ![eq](images/eq341.jpg) 不是一个张量，而是一个标量值。

#### 计算梯度

一旦我们得到了输出代价 ![eq](images/eq35.jpg)，就可以使用当前所用代价函数的导数来计算第一个梯度 ![eq](images/eq36.jpg)。这个梯度的实际取值将取决于具体的代价函数以及 ![eq](images/eq37.jpg) 和 T 的值。由于它是用 ![eq](images/eq371.jpg) 的系数表示的，因此该梯度是一个大小为 3 的向量：

![eq](images/eq38.jpg)

现在，让我们取激活函数关于 ![eq](images/eq39.jpg) 的雅可比（Jacobian）矩阵。注意，这个雅可比矩阵是一个方阵：

![eq](images/eq40.jpg)

一旦我们拥有了梯度 ![eq](images/eq411.jpg) 和 ![eq](images/eq42.png)，就可以计算梯度 ![eq](images/eq431.jpg)：

![eq](images/eq44.jpg)

由于 ![eq](images/eq391.jpg) 的大小为 3，![eq](images/eq432.jpg) 同样是一个大小为 3 的向量：

![eq](images/eq45.jpg)

最后，我们可以利用 ![eq](images/eq433.jpg) 计算两个重要的梯度。第一个是真正的权重更新量 ![eq](images/eq46.jpg)：

![eq](images/eq47.jpg)

第二个是误差传播量 ![eq](images/eq48.jpg)：

![eq](images/eq49.jpg)

这一操作产生一个大小为 5 的向量：

![eq](images/eq50.jpg)

由此便完成了第 2 层的梯度计算。完成这一计算后，我们可以将 ![eq](images/eq481.jpg) 喂入下一层，按照我们在这里对第 2 层所做的相同方式，继续计算接下来的梯度 ![eq](images/eq511.jpg) 和 ![eq](images/eq521.jpg)。最后，利用它来计算最后一个梯度。

### 向量化反向传播

在训练网络时，我们倾向于使用包含数百乃至数千条记录（registers）的大批量（batch），而不是只用单个训练样本。正如本书第一章所讨论的，我们使用向量化（vectorization）来实现这一点，即一次性计算多个样本，以减少总体执行时间。

乍看之下，向量化反向传播似乎相当直观。让我们首先将输入 *X* 和目标 *T* 定义为大小分别为 (*n* × 10) 和 (*n* × 3) 的矩阵：

![eq](images/eq54.jpg)

这里，*n* 被称为批大小（batch size）。现在，*X* 的每一行包含单个输入的数据，*T* 的每一行包含 *X* 中对应行的目标。因此，配对 (*X*, *T*) 保存了这 *n* 个样本的全部数据。

#### 向量化前向传播

向量化前向步骤（forward propagation pass）是直截了当的。前向步骤本质上由两种运算组成：矩阵乘积与激活函数计算：

![eq](images/eq55.jpg)

Eigen 的矩阵乘积是高度向量化的。注意，矩阵乘积的输出是一个包含相同输出序列的矩阵。例如，计算以下两个乘积：

![eq](images/eq56.jpg)

等价于只计算一个乘积：

![eq](images/eq57.jpg)

由于矩阵乘积在向量化方面高度优化，将 *n* 个输入堆叠进单个矩阵、只执行一次运算，比针对单个输入运行 *n* 次要快得多。

关于激活函数的向量化，由于激活函数的公式并非预先固定，我们无法保证每个激活函数都能被向量化。然而，最流行的激活函数，如 sigmoid、ReLU 和 softmax，都是可向量化的。

#### 向量化反向步骤

反向步骤（backward pass）中的大多数运算同样是可向量化的。例如，权重梯度的计算是一个常规的矩阵乘积，即便 ![eq](images/eq59.jpg) 和 ![eq](images/eq60.jpg) 都是矩阵，它也是可向量化的：

![eq](images/eq58.jpg)

反向步骤中的大多数运算都是如此。然而，在一个关键点处我们会遇到一种不同的模式：即 ![eq](images/eq611.jpg) 的计算。让我们回顾一下针对 Z 中单个样本求得 ![eq](images/eq612.jpg) 的公式：

![eq](images/eq621.jpg)

结果，当把多个样本批量放入单个矩阵 ![eq](images/eq392.jpg) 中时，![eq](images/eq153.jpg) 不再是一个普通的（二维）矩阵，而是一个 3 阶（3-rank）张量：

![eq](images/eq64.jpg)

现在，对于来自 ![eq](images/eq393.jpg) 的每个向量 ![eq](images/eq66.jpg)，我们都有一个方阵雅可比 ![eq](images/eq65.jpg)：

![](images/Figure_10.9.png)

**图 10.9：3 阶梯度**

因此，梯度 ![eq](images/eq613.jpg) 的计算不再是一个常规的矩阵乘积：

![eq](images/eq67.jpg)

这一操作由对每个第 *i* 个元素 ![eq](images/eq68.jpg) 与对应的第 *i* 个方阵雅可比 ![eq](images/eq69.jpg) 做矩阵乘积构成，其中 *i* 表示批量中的一个元素。我们将这一操作命名为分批矩阵乘法（Batched Matrix Multiplication，BMM），如下图所示：

![](images/Figure_10.10.png)

**图 10.10：使用分批矩阵乘法进行计算**

考虑到 ![eq](images/eq73.jpg) 的大小为 (*n* × 1 × *S*)，而 ![eq](images/eq74.jpg) 的大小为 (*n* × *S* × *S*)，因此 ![eq](images/eq75.jpg) 的结果大小为 (*n* × 1 × *S*)。注意，在此操作之后，我们可以将 ![eq](images/eq751.jpg) 重塑（reshape）为一个大小为 (*n* × *S*) 的 2 阶张量。

BMM 对于反向传播至关重要，因为它消耗海量的数据与处理时间，并带来严重的可扩展性问题。在本章后面，我们将讨论一些应对此问题的策略，旨在降低计算 ![eq](images/eq752.jpg) 的总成本。

## 反向传播伪代码

既然我们已经知道如何推导反向传播公式，就可以通过伪代码来描述该算法了：

BACKPROPAGATION(X, T, η, MAX_EPOCHS, LAYERS, Cost_fn):

DO:

epoch = 0

WHILE epoch < MAX_EPOCHS:

DO:

Y = FORWARD(X, LAYERS)

Grads = BACKWARD(T, Y, LAYERS, Cost_fn)

UPDATE(LAYERS, Grads, η)

epoch++

END

END

如果我们将这一描述与 *第 9 章，编码梯度下降算法* 中对梯度下降的描述进行比较，就会发现这两种算法本质上其实是同一个过程。两种算法之间的关键区别在于反向传播中存在“层”。与梯度下降一样，反向传播由 3 个子过程组成：`FORWARD`、`BACKWARD` 和 `UPDATE`。让我们从描述 `FORWARD` 过程开始：

FORWARD(X, LAYERS):

DO:

input = X

FOR EACH layer L IN LAYERS:

DO:

Z = input x L.weigths

Y = L.activation(Z)

input = Y

END

return input

END

`BACKWARD` 可以描述如下：

BACKWARD(T, Y, LAYERS, Cost_fn):

DO:

Grads = []

dC_dY = Cost_fn.derivative(T, Y)

FOR EACH layer L IN reverse(LAYERS):

DO:

dY_dZ = L.activation.derivative()

dC_dZ = dC_dY dY_dZ

dC_dW = dC_dZT x L.input

Grads.add(dW)

dC_dY = dC_dZ x L.weightsT

END

return reverse(Grads)

END

最后，`UPDATE` 过程如下：

UPDATE(LAYERS, Grads, η):

DO:

input = X

FOR i = 0 TO length(LAYERS) - 1:

DO:

L = LAYERS[i]

Grad = Grads[i]

L.weights = L.weights – η x Grad

END

END

最后这一行：

L.weights = L.weights – η x Grad

被称为更新规则（update rule）。在后续的章节中，我们将学习如何通过改变更新规则中权重的更新方式来优化算法的收敛。

事实上，反向传播并不是一个复杂的算法。我们在前向步骤中遍历各层以生成输出。然后，在反向步骤中，我们再次遍历各层（但按逆序），计算每一层的梯度。一旦求出了梯度，我们就按照更新规则更新各层。我们按照总的轮次（epoch）数或采用其他停止条件来重复这些步骤。

如果网络只有一层，那么反向传播与梯度下降就是完全相同的算法。事实上，人们经常仅用反向传播来指代应用链式法则计算梯度的那种方式。

既然我们已经理解了反向传播的工作原理，现在就到了转入算法实现的时候。这部分内容将在下一节介绍。

## 实现反向传播的第一版

让我们开始编写反向传播的第一版实现。在现阶段，我们只关心学习如何正确执行前向步骤与反向步骤，并特别关注如何准确地计算梯度。

在这个例子中，我们将实现一个简单网络的训练，该网络仅由四层组成：输入层、第一个隐藏层、第二个隐藏层以及输出层。请参考下图：

![](images/Figure_10.11.png)

**图 10.11：本例所用的四层网络**

除了简单之外，这个网络具备我们用来说明反向传播工作原理所需的全部要素。在本例中，我们假设隐藏层是使用 ReLU 的稠密层（dense layer），而输出层使用 softmax 激活。

### 训练循环

训练循环就是前面一节所介绍的伪代码的直译：

```
template <typename T>
T loop(const Tensor<T, 2> &TRUE, const Tensor<T, 2> &X,
Tensor<T, 2> &W0, Tensor<T, 2> &W1, Tensor<T, 2> &W2,
const T learning_rate)
{

// 前向步骤
auto [Z0, Z1, Z2, Y0, Y1, Y2] = forward(X, W0, W1, W2);

// 输出代价
CategoricalCrossEntropy cost_fn;
T LOSS = cost_fn.evaluate(TRUE, Y2);

// 反向步骤
auto [grad0, grad1, grad2] = backward(TRUE, X, Z0, Z1, Z2, Y0, Y1, Y2, W0, W1, W2);

// 更新步骤
update(W0, W1, W2, grad0, grad1, grad2, learning_rate);

return LOSS;
}
```

> **注：**出于简化的考虑，本实现使用函数，并将状态变量作为参数传递。不过，在更具复用性的场景中，我们应当使用类来保存数据和行为。

接下来让我们看看 forward、backward 和 update 步骤的实现。

### 前向步骤

前向步骤正如其名，简单至极：

```
template <typename T>
auto forward(const Tensor<T, 2> &X, const Tensor<T, 2> &W0, 
const Tensor<T, 2> &W1, const Tensor<T, 2> &W2)
{
const array<IndexPair<T>, 1> contract_dims = {IndexPair<T>(1, 0)};

// 第一个隐藏层
ReLU relu;
Tensor<T, 2> Z0 = X.contract(W0, contract_dims);
Tensor<T, 2> Y0 = relu.evaluate(Z0);

// 第二个隐藏层
Tensor<T, 2> Z1 = Y0.contract(W1, contract_dims);
Tensor<T, 2> Y1 = relu.evaluate(Z1);

// 输出层
Softmax softmax;
Tensor<T, 2> Z2 = Y1.contract(W2, contract_dims);
auto Y2 = softmax.evaluate(Z2);

return std::make_tuple(Z0, Z1, Z2, Y0, Y1, Y2);
}
```

像往常一样，我们使用模板函数。这样一来，我们就可以用不同的数据类型（如 double 或 float）复用我们的代码。

注意，我们返回了激活值 `Z` 以及每一层的输出 `Y`。如后文所述，它们将在反向步骤中用于计算梯度。

### 反向步骤

与 `forward` 从输入流向输出层不同，`backward` 从计算输出损失梯度开始，然后按逆序将误差传播到每一层。其目标是求得每个权重 `W0`、`W1` 和 `W2` 关于输出代价的梯度。下图展示了这一计算过程：

![](images/Figure_10.12.png)

**图 10.12：反向步骤中梯度计算的流动**

每一层的梯度可以使用如下函数计算：

```
template <typename T, typename Activation>
auto gradient(const Tensor<T, 2> &dC_dY, const Tensor<T, 2> &input,
const Tensor<T, 2> &Z, const Tensor<T, 2> &Y, const Tensor<T, 2> &W,
const Activation &activation, const bool propagate = true)
{
const int batch_size = input.dimension(0);
// 计算 dY_dZ

Tensor<float, 3> dY_dZ = activation.jacobian(Z);

// 将 dC_dY 重塑为 3D 以满足 BMM
const array<Index, 3> dC_dY_3D_dim = {batch_size, 1, Y.dimension(1)};
Tensor<float, 3> dC_dY_3D = dC_dY.reshape(dC_dY_3D_dim);

// 使用 BMM 计算 dC_dZ
Tensor<float, 3> dC_dZ = batched_matrix_multiplication(dC_dY_3D, dY_dZ);
// 计算 dC_dW
const array<IndexPair<T>, 1> product_dims_0_0 = {IndexPair<T>(0, 0)};
const array<Index, 2> dC_dW_dim = {W.dimension(0), W.dimension(1)};
Tensor<float, 2> dC_dW = input.contract(dC_dZ, product_dims_0_0).reshape(dC_dW_dim);
Tensor<float, 2> grad = dC_dW / dC_dW.constant(batch_size);

Tensor<float, 2> downstream;
if (propagate) { // 仅对第一个隐藏层为 false
// 为前一层计算误差传播 dC_dY
const array<Index, 2> error_propagation_dim = {batch_size, input.dimension(1)};
const array<IndexPair<T>, 1> product_dims_2_1 = {IndexPair<T>(2, 1)};
downstream = dC_dZ.contract(W, product_dims_2_1).reshape(error_propagation_dim);
}

return std::make_tuple(grad, downstream);
}
```

按照反向流动的顺序，我们可以将 backward 实现如下：

```
template <typename T>
auto backward(const Tensor<T, 2> &TRUE, const Tensor<T, 2> &X,
const Tensor<T, 2> &Z0, const Tensor<T, 2> &Z1, const Tensor<T, 2> &Z2,
const Tensor<T, 2> &Y0, const Tensor<T, 2> &Y1, const Tensor<T, 2> &Y2,
const Tensor<T, 2> &W0, const Tensor<T, 2> &W1, const Tensor<T, 2> &W2)
{

const int batch_size = TRUE.dimension(0);

// 第一步，计算输出损失梯度 dC_dY2

CategoricalCrossEntropy cost_fn;
auto dC_dY2 = cost_fn.derivative(TRUE, Y2);

// 第二步：计算权重梯度

Softmax softmax;
ReLU relu;

auto [grad2, dC_dY1] = gradient(dC_dY2, Y1, Z2, Y2, W2, softmax);

auto [grad1, dC_dY0] = gradient(dC_dY1, Y0, Z1, Y1, W1, relu);

auto [grad0, _]      = gradient(dC_dY0, X,  Z0, Y0, W0, relu, false);

return std::make_tuple(grad0, grad1, grad2);
}
```

不难看出，反向步骤是反向传播中较为复杂的一步。这种复杂性也带来了主要的内存与处理开销。在下一节中，我们将学习如何应对这些问题。但首先，我们需要理解这个原始版本是如何工作的。

简而言之，这个反向示例的做法是：使用代价函数计算 `dC_dY2`，然后利用 `dC_dY2` 计算权重 `W2` 的梯度 `dC_dW2` 以及误差传播梯度 `dC_dY1`，进而求得 `dC_dW1`。这个过程重复进行以计算 `dC_dW0`。

注意，函数 `gradient()` 使用 `dC_dY` 和 `dY_dZ`，通过函数 `batched_matrix_multiplication()` 来求得 `dC_dZ`。

注意：就处理和内存而言，dC_dZ 的计算实际上是反向传播中的关键步骤。

实现 `batched_matrix_multiplication` 有多种方式。在本例中，我们使用如下这种直白的实现：

```
template <typename T>
const Tensor<T, 3> batched_matrix_multiplication(const Tensor<T, 3>& A, const Tensor<T, 3>& B)
{
const int batch_size = A.dimension(0);
const int dim1 = A.dimension(1);
const int dim2 = B.dimension(2);
Tensor<T, 3> output(batch_size, dim1, dim2);
const array<IndexPair<T>, 1> dims = {IndexPair<T>(1, 0)};
for (int i = 0; i < batch_size; ++i) {
auto B_chip = B.template chip<0>(i);
output.template chip<0>(i) = A.template chip<0>(i).contract(B_chip, dims);
}
return output;
}
```

一旦求出了 `dC_dZ`，`gradient()` 就用它来计算权重梯度 `dC_dW` 和误差传播量。最后，`backward()` 返回三个梯度 `[grad0, grad1, grad2]`，它们将用于更新权重。

### 更新步骤

一旦获得了梯度，算法就可以按如下方式更新权重：

```
template <typename T>
void update(Tensor<T, 2> &W0, Tensor<T, 2> &W1, Tensor<T, 2> &W2,
Tensor<T, 2> &grad0, Tensor<T, 2> &grad1, Tensor<T, 2> &grad2,
const T learning_rate)
{
W0 = W0 - grad0 * grad0.constant(learning_rate);
W1 = W1 - grad1 * grad1.constant(learning_rate);
W2 = W2 – grad2 * grad2.constant(learning_rate);
}
```

在 *第 13 章，实现优化器* 中，我们将讨论如何修改更新步骤以纳入诸如 RMSprop 和 Adam 之类的优化器（optimizer）。这些优化器能够改善算法的搜索过程，从而得到更精确的模型。

`forward`、`backward` 和 `update` 步骤在训练循环中持续执行，直到某个停止条件被触发。让我们在下一节中通过实践来看看。

### 在 MNIST 数据集上运行我们的第一版实现

正如 *第 3 章，测试深度学习代码* 中所讨论的，我们很难判定一个算法实现何时是正确的。为了就此提供一些指导，始终建议使用一个已知的基准（benchmark）来训练模型。在我们的例子中，我们将使用 MNIST 这一包含手写数字的流行数据库来检验我们的实现。

#### MNIST 数据集

MNIST 数据集由 6 万张手写数字的小尺寸图像组成。所有数字都以 *28×28* 的灰度图像形式存储在一个名为 `train-images.idx3-ubyte` 的文件中。每张图像都有一个对应的标签（label），即一个从 0 到 9 的整数，代表图像中所写的数字。这些标签存储在一个名为 `train-labels.idx1-ubyte` 的文件中。

你可以在本书的 GitHub 仓库中找到加载 MNIST 并显示其图像的代码。请参考 *图 10.11* 和 *图 10.12*：

```
int main(int, char **)
{
try
{
std::cout << "Loading data...\n";

auto [training_images, training_labels, test_images, test_labels] = load_mnist("data/mnist");

navigate(training_images, training_labels);

std::cout << "exiting...\n";
}
catch (std::exception const &e)
{
std::cerr << "Exception: " << e.what() << std::endl;
return -1;
}

return 0;
}
```

![](images/Figure_10.13.png)

**图 10.13：浏览 MNIST 数据集。样本 0。**

![](images/Figure_10.14.png)

**图 10.14：浏览 MNIST 数据集**

在下一节训练模型时，我们将再次使用如下函数来加载 MNIST 数据集：

```
auto [training_images, training_labels, test_images, test_labels] = load_mnist("data/mnist");
```

#### 使用 MNIST 训练一个模型

既然我们已经知道如何加载 MNIST，就让我们用它来训练一个模型：

```
int main(int, char **)
{
srand(seed);

auto [training_images, training_labels, test_images, test_labels] = load_mnist("../../data/mnist");
std::cout << "Data loaded!\n";
std::cout << "training_images: " << training_images.dimensions() << "\n\n";
std::cout << "training_labels: " << training_labels.dimensions() << "\n\n";

const int input_size = training_images.dimension(1);
const int output_size = training_labels.dimension(1);

const int hidden_units_0 = 128;
const int hidden_units_1 = 64;

Tensor<float, 2> W0 = glorot_uniform_initializer(input_size, hidden_units_0);
Tensor<float, 2> W1 = glorot_uniform_initializer(hidden_units_0, hidden_units_1);
Tensor<float, 2> W2 = glorot_uniform_initializer(hidden_units_1, output_size);

const int MAX_EPOCHS = 20;
const float learning_rate = 0.1f;

int epoch = 0;

while (epoch++ < MAX_EPOCHS)
{

auto begin = high_resolution_clock::now();

float training_loss = loop(training_labels, training_images, W0, W1, W2, learning_rate);

auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);

auto training_pred = predict(training_labels, training_images, W0, W1, W2);
float training_acc = accuracy(training_labels, training_pred);

std::cout << "epoch:\t" << epoch
<< "\ttook:\t" << duration.count() << " mills\t"
<< "\ttraining_loss:\t" << training_loss
<< "\ttraining_acc:\t" << training_acc
<< "\n";

}
return 0;
}
```

这段代码与 *第 9 章，编码梯度下降算法* 中介绍的非常相似。这里最重要的区别在于，我们训练的是一个具有 4 层的模型（输入层、两个隐藏层和输出层），而不是一个两层的模型。

> **注：**建议读者将函数打包进一个或多个层（Layer）类（如 Input、Dense 等）中。事实上，这正是我们在后续章节中介绍算法的方式。

训练循环执行 `MAX_EPOCHS` 次，为每个轮次计算训练损失（training loss）与准确率（accuracy）。

> **注：**准确率以及其他评价指标（evaluation metrics）将在第 11 章，实现交叉验证、小批量（mini batching）与模型性能指标中介绍。

执行这段代码会得到与此类似的输出：

![](images/Figure_10.15.png)

**图 10.15：使用 MNIST 数据集训练我们的第一版实现**

这一输出表明，代价在每一轮次之后都持续下降，这正是算法正确的一个标志。注意，权重是使用 Glorot 均匀初始化（glorot uniform initialization）来初始化的：

```
auto glorot_uniform_initializer = [](int rows, int cols) {
float range = sqrt(6.f / (rows + cols));
std::uniform_real_distribution<float> uniform_distro(-range, range);
Tensor<float, 2> result(rows, cols);
result = result.unaryExpr([&uniform_distro](float)
{ return uniform_distro(rng); });
return result;
};
```

因此，每一次执行都会产生一个不同（但在统计上相似）的输出。为了评估，我们可以将前面的输出与使用 Google TensorFlow 训练一个等效网络所取得的性能进行比较：

```
import tensorflow as tf
import keras
from keras import layers

inputs = keras.Input(shape=(784,), name="digits")
x = layers.Dense(128, activation="relu", use_bias=False)(inputs)
x = layers.Dense(64, activation="relu", use_bias=False)(x)
outputs = layers.Dense(10, activation="softmax", use_bias=False, name="predictions")(x)

model = keras.Model(inputs=inputs, outputs=outputs)

(x_train, y_train), (x_test, y_test) = keras.datasets.mnist.load_data()
x_train = x_train.reshape(60000, 784).astype("float32") / 255
y_train = tf.one_hot(y_train, 10)

model.compile(optimizer=keras.optimizers.SGD(learning_rate=0.1, momentum=0.0),
loss=keras.losses.CategoricalCrossentropy(),  metrics=[keras.metrics.CategoricalAccuracy()])

print("Fitting model on training data")
model.fit( x_train, y_train, batch_size=60000, epochs=20)
```

运行这段 TensorFlow 代码会得到：

![](images/Figure_10.16.png)

**图 10.16：使用 Google TensorFlow 训练一个等效模型**

如果我们把 C++ 代码和 TensorFlow 代码各自运行足够多次，最终会发现两种实现在最终的损失与准确率上统计等价。

然而，我们的 C++ 实现耗时长得惊人，使得模型收敛过慢。这是为什么呢？

确实，我们的第一版 C++ 代码处理时间之所以如此之长，是因为我们完全没有考虑任何优化。下一节将探讨一些方法，让这一训练运行得快得多。

## 提升反向传播的处理性能

尽管我们的反向传播实现成功地将模型拟合到了 MNIST 的数据上，但每个训练轮次所花费的时间过高。与在同一台机器上使用 Google TensorFlow 训练等效网络相比，后者每轮次约需 90 毫秒，比我们的实现快了 100 倍。

分析我们的实现后，我们意识到主要的瓶颈在于梯度的计算方式。具体而言，分批矩阵乘法消耗了大部分的处理时间。因此，分批矩阵乘法将成为我们首先要改进的地方。

此外，我们还会发现，我们的代码正在浪费一些宝贵的机会来节省处理时间和内存。这些机会也将在下一节中加以解决。

### 攻克分批矩阵乘法

正如本章前面所讨论的，分批矩阵乘法在整个算法的处理时间中起着关键作用。因此，大幅缩短算法时间的一种做法就是干脆避开分批矩阵乘法。在以下两种情形下可以避开分批矩阵乘法：

- 当激活函数是逐系数（coefficient-wise）的时，其雅可比矩阵是对角矩阵。我们可以利用这一信息来减少计算梯度 ![eq](images/eq753.jpg) 的运算量。
- 即便激活函数不是逐系数的，某些代价函数的组合也能提供对 ![eq](images/eq754.jpg) 的快速计算。

幸运的是，上述两种情形都非常常见。我们接下来将分别介绍它们。

#### 针对逐系数激活函数避免分批矩阵乘法

避免分批矩阵乘法的第一种也是最直截了当的方式，适用于激活函数是逐系数的情况，例如 sigmoid 和 ReLU。请考虑如下所示的通用激活函数表示：

![](images/Figure_10.17.png)

**图 10.17：单层中的计算流**

红色虚线箭头表示每个 ![eq](images/eq76.jpg) 系数对 ![eq](images/eq77.jpg)（对应于 ![eq](images/eq78.jpg)）系数的贡献。黑色实线箭头表示 ![eq](images/eq771.jpg) 与 ![eq](images/eq79.jpg) 之间的直接依赖关系。很容易看出，由于 Z 与 Y 的组合关系，红色虚线箭头的数量多于黑色实线箭头。因此，梯度 ![eq](images/eq154.jpg) 是一个如下形式的矩阵：

![eq](images/eq80.jpg)

幸运的是，少数激活函数（如 softmax）正是这种情况。让我们回顾一下 softmax 的定义公式：

![eq](images/eq811.jpg)

由于分母中存在求和，每个输出 ![eq](images/eq772.jpg) 都依赖于 *Z* 中的每一个系数。因此，一个含有五个单元的 softmax 层的雅可比矩阵为：

![eq](images/eq82.jpg)

其中 ![eq](images/eq83.jpg) 表示 ![eq](images/eq84.jpg)。

与 softmax 不同，一般的激活函数都是逐系数函数。例如，考虑 ReLU 的公式：

![eq](images/eq85.jpg)

由于 ![eq](images/eq773.jpg) 的值只依赖于对应的系数 ![eq](images/eq791.jpg)，因此只要 ![eq](images/eq781.jpg)，每个偏导数 ![eq](images/eq86.jpg) 就为零。于是，含有五个单元的 ReLU 激活的雅可比矩阵可以表示为：

![eq](images/eq87.jpg)

这个雅可比矩阵是对角矩阵的一个例子，而对角矩阵又是稀疏矩阵（sparse matrix）的一种特例。

> **注：**在稀疏矩阵中，只有少数元素具有非零值。

当然，大量非对角线上的零可能会导致内存与处理时间的浪费，从而带来改进的机会。例如，如果我们尝试计算梯度 ![eq](images/eq72.jpg)：

![eq](images/eq88.jpg)

我们会得到关于 ![eq](images/eq721.jpg) 的如下公式：

![eq](images/eq89.jpg)

其中该运算表示逐系数乘积（coefficient-wise product）。由于逐系数乘积的代价是线性的，而矩阵乘积的代价为 *O*(*M*³)，因此使用上述公式计算一批 ![eq](images/eq93.jpg) 和 ![eq](images/eq155.jpg) 比直接计算原始的分批矩阵乘法要快得多。

总结如下：

- 这种方法的优点在于，它将使用分批矩阵乘法的 *O(N · M³)* 代价降低到了仅仅 *O(N · M)*。
- 缺点在于，这种方法对逐系数之外的激活函数（如 softmax）无效。

一般而言，内层（inner layers）使用的是逐系数激活函数，如 ReLU 或 sigmoid。应用这一优化能从根本上改进这些层的计算，从而带来巨大的性能提升。

#### 在使用交叉熵损失与 softmax 时避免分批矩阵乘法

由于 Softmax 的雅可比矩阵不是对角的，前面那种将分批矩阵乘法转换为简单逐系数乘积的方法并不适用。然而，如果损失代价函数是交叉熵损失（cross-entropy loss），我们就可以用一个线性计算来替代分批矩阵乘法。理解我们如何做到这一点是很直观的。再次考虑 Softmax 的雅可比矩阵 ![eq](images/eq156.jpg)：

![eq](images/eq90.jpg)

现在，让我们回顾一下关于输出 ![eq](images/eq103.jpg) 的交叉熵导数：

![eq](images/eq911.jpg)

利用 softmax 中 ![eq](images/eq921.jpg) 这一事实，我们会发现梯度 ![eq](images/eq722.jpg) 可以直接通过以下方式得到：

![eq](images/eq931.jpg)

我们再次用一个简单的线性运算降低了计算整批矩阵乘法的代价，从而在空间和时间上带来了可观的收益。

总结如下：

- 这种方法的优点在于，它将分批矩阵乘法的 *O(N · M³)* 代价降低到了仅仅 *O(N · M)*。
- 缺点在于，这种方法仅在最后一层使用 softmax 且与交叉熵代价函数配合时才有效。

在实践中，这一缺点并不致命，因为交叉熵代价与 softmax 实际上是当今所有分类器（classifier）的标准配置。注意，二元交叉熵（binary cross-entropy）是交叉熵损失的一种特例。因此，当网络只有两个输出时，这种方法同样适用。

#### 并行的分批矩阵乘法

假设你无法通过上面任何一种替代方案来避免分批矩阵乘法。在这种情况下，你唯一能做的就是把分批矩阵乘法运行起来。如果你属于这种情况，可以考虑使用 C++ 内置的并行机制或 Boost Thread Pool API 来执行该任务。例如，请看下面这个单线程串行分批矩阵乘法的实现：

```
Eigen::Tensor<float, 2> serial_batched_matrix_multiplication(const Eigen::Tensor<float, 2> &A, const Eigen::Tensor<float, 3> &B)
{
const int batch_size = A.dimension(0);
const int input_size = B.dimension(1);
// 断言 input_size == A.dimension(1) ！！！
const int output_size = B.dimension(2);
Eigen::Tensor<float, 2> result(batch_size, output_size);

const Eigen::array<Eigen::Index, 2> B_i_dim = {input_size, output_size};
const Eigen::array<Eigen::IndexPair<int>, 1> contract_dims = {Eigen::IndexPair<int>(1, 0)};

const Eigen::array<Eigen::Index, 2> A_extent = {1, input_size};
const Eigen::array<Eigen::Index, 3> B_extent = {1, input_size, output_size};

const auto mulmat_slice = [&](int index) {
Eigen::array<Eigen::Index, 2> A_offset = {index, 0};
Eigen::array<Eigen::Index, 2> B_offset = {index, 0, 0};

auto A_i = A.slice(A_offset, A_extent);
auto B_i = B.slice(B_offset, B_extent).reshape(B_i_dim);
auto R_i = A_i.contract(B_i, contract_dims);

result.slice(offset, output_extent) = R_i;
};

std::vector<int> batch(batch_size);
std::iota(batch.begin(), batch.end(), 0);
std::for_each(batch.begin(), batch.end(), mulmat_slice);

return result;
}
```

这一操作代价极高，因为它执行了 `batch_size` 次 `tensor contraction` 调用。如果我们没有其他办法避开这一操作，就可以尝试通过并行运行它来减少总体时间。一个简单的做法是使用 C++ 内置的并行机制来运行 `for_each` 循环：

```
std::for_each(std::execution::par, batch.begin(), batch.end(), mulmat_slice);
```

这一次，我们调用 `for_each,` 时传入了一个新的参数 `std::execution::par`。设置 `std::execution::par` 会让 `for_each` 并行运行，在底层使用某个可用的多线程后端（通常是 TBB [3] 或 OpenMP [4]）。使用 `std::execution::par` 的一个缺点是，我们无法控制该任务可以使用多少个线程。针对这一问题的一种替代方案是使用 Boost Thread Pool [5]：

```
#include <boost/asio/thread_pool.hpp>
#include <boost/asio/post.hpp>

const int threads = 4;
boost::asio::thread_pool pool(threads);
for (int i = 0; i < batch_size; ++i)
{
boost::asio::post(pool, std::bind(mulmat_slice, i));
}
pool.join();
```

Boost 线程池（thread pool）会并行运行 `mulmat_slice`，就像使用 `std::execution::par` 运行 `for_each` 一样。然而，这样一来，我们就能对最大线程数量施加一定的控制：

```
const int threads = std::thread::hardware_concurrency();
boost::asio::thread_pool pool(threads);
```

这两行代码将可用线程数设置为实际的可用处理器核心数。尽管这并不能决定实际的线程数量，但它提供了一定的控制力。

Eigen 还内置了一个基于 ThreadPool 设备的多线程机制，这是并行执行 `batched_matrix_multiplication` 的另一种替代方案。这一技术将在下一节讲解。

注意：在使用并行编程时，请确保你的最终实现是无锁（lock-free）的，或者不存在未受保护的数据依赖。如果代码不是无锁的，你需要使用诸如 std::lock_guard<std::mutex> 之类的锁来保护可共享的数据。

只有当前面所有的替代方案都不可用时，才将分批矩阵乘法作为最后的手段来使用。解决分批矩阵乘法对于反向传播至关重要。然而，要实现高性能执行，还有其他重要的考量。这些内容将在下一节介绍。

### 通用张量编程优化指南

本节讨论一些以优化方式实现张量代码的准则。

#### 使用 Eigen 内置的并行计算

反向传播在很大程度上是一个顺序算法。在前向传播中，我们必须先计算出当前层的输出，才能计算下一层的状态。在反向传播中，我们必须从最后一层到第一层，逐个计算每一层的梯度。

因此，在运行反向传播时很难想到使用并行计算。然而，该算法经常对海量数据执行大规模计算。Eigen API 内置了一种机制，可以并行运行那些密集的计算：即 Eigen ThreadPool API。请看下面的例子：

```
#include <unsupported/Eigen/CXX11/Tensor>

Eigen::Tensor<float, 2> A(1024, 1024);
Eigen::Tensor<float, 2> B(1024, 1024);

Eigen::array<Eigen::IndexPair<int>, 1> op_dims = {Eigen::IndexPair<int>(1, 0)};
Eigen::Tensor<float, 2> C = A.contract(B, op_dims);
```

这段代码只是使用单个处理器执行两个大张量之间的收缩（contraction）。我们可以通过一个简单的语法来改变这一行为：

```
#define EIGEN_USE_THREADS
#include <Eigen/ThreadPool>

#include <unsupported/Eigen/CXX11/Tensor>

Eigen::Tensor<float, 2> A(1024, 1024);
Eigen::Tensor<float, 2> B(1024, 1024);

const int threads = 4;
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice thread_pool_device(&tp, threads);

Eigen::array<Eigen::IndexPair<int>, 1> op_dims = {Eigen::IndexPair<int>(1, 0)};
Eigen::Tensor<float, 2> C(1024, 1024);
C.device(thread_pool_device) = A.contract(B, op_dims);
```

这一次，收缩是由从一个 Eigen 线程池中取得的四个线程来执行的。根据硬件的可用情况，在四个处理器上执行这一操作大约能带来四倍的加速。

注意：要使用 Eigen ThreadPool 头文件，必须定义 EIGEN_USE_THREADS。

`ThreadPool` 设备的一个典型用途就是 `batched_matrix_multiplication`。前面那个定义可以修改如下：

```
template <typename Device>
const Eigen::Tensor<float, 3> batched_matrix_multiplication(const Device &device, const Eigen::Tensor<float, 3>& A, 
const Eigen::Tensor<float, 3>& B) const
{
typedef Eigen::Tensor<float, 3>::DimensionPair DimPair;
Eigen::array<DimPair, 1> dims{DimPair(1, 0)};
const int batch_size = A.dimension(0);
const int dim1 = A.dimension(1);
const int dim2 = B.dimension(2);
Eigen::Tensor<float, 3> output(batch_size, dim1, dim2);
for (int i = 0; i < batch_size; ++i) {
output.chip<0>(i).device(device) = A.chip<0>(i).contract(B.chip<0>(i), dims);
}
return output;
}
```

现在，我们可以通过如下方式调用 `batched_matrix_multiplication`：

```
const int threads = 4;
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice thread_pool_device(&tp, threads);

auto Z = batched_matrix_multiplication(thread_pool_device, X, Y);
```

其中 `X` 和 `Y` 都是 3 阶（rank-3）张量。

使用多核处理海量计算通常比单个处理器更快。然而，另一种被称为 GPU 编程的并行计算方案在过去十年中获得了更多的关注。在深度学习语境下使用 GPU 的方法将在下一节讲解。

#### 在 GPU 上运行

最初，图形处理器（GPU）被设计用来提升游戏以及视频/照片编辑软件的性能。然而，很长一段时间以来，机器学习界都在考虑使用这些板卡来缩短训练时间。

2012 年，*Krizhevsky*、*Sutskever* 和 *Hinton* [6] 开发了 AlexNet 网络，赢得了 2012 年的 *ILSVRC——ImageNet 大规模视觉识别挑战赛（ImageNet Large Scale Visual Recognition Challenge）*。这项工作最重要的成就之一，就是使用 GPU 来训练 AlexNet，使得训练具有大量参数的网络成为可能。自那时起，GPU 在训练深度学习模型方面逐渐流行开来。

如今，编写运行在 GPU 上的深度学习代码虽不能说轻而易举，但已比 2012 年容易得多。让我们介绍一下 Eigen Tensor API 的一些特性，以便使用 CUDA 在 NVIDIA 设备上运行对性能至关重要的函数。

> **注：**CUDA 是 NVIDIA 的一项专有技术，它允许将代码实现为运行在一系列 NVIDIA 显卡上。

请看下面这个使用 Eigen 和 CUDA 在 GPU 上运行收缩的例子：

```
Tensor<float, 2> run_gpu_contraction(const Tensor<float, 2> &A, const Tensor<float, 2> &B)
{
const int M = A.dimension(0);
const int K = A.dimension(1); // for production, assert K == B.dimension(0)
const int N = B.dimension(1);

// allocating data on GPU

std::size_t A_bytes = M * K * sizeof(float);
std::size_t B_bytes = K * N * sizeof(float);

float *A_data;
float *B_data;

gpuMalloc((void **)(&A_data), A_bytes);
gpuMalloc((void **)(&B_data), B_bytes);

gpuMemcpy(A_data, A.data(), A_bytes, gpuMemcpyHostToDevice);
gpuMemcpy(B_data, B.data(), B_bytes, gpuMemcpyHostToDevice);

auto M_array = Eigen::array<int, 2>{M, K};
auto K_array = Eigen::array<int, 2>{K, N};
Eigen::TensorMap<Eigen::Tensor<float, 2>> A_on_GPU(A_data, M_array);
Eigen::TensorMap<Eigen::Tensor<float, 2>> B_on_GPU(B_data, K_array);

std::size_t result_bytes = M * N * sizeof(float);
float *result_data;
gpuMalloc((void **)(&result_data), result_bytes);
auto n_array = Eigen::array<int, 2>{M, N};
Eigen::TensorMap<Eigen::Tensor<float, 2>> gpu_result(result_data, n_array);

// running contraction on GPU
Eigen::GpuStreamDevice stream;
Eigen::GpuDevice gpu_device(&stream);
Eigen::array<Eigen::IndexPair<int>, 1> dims = {Eigen::IndexPair<int>(1, 0)};
gpu_result.device(gpu_device) = A_on_GPU.contract(B_on_GPU, dims);

// copying the result data to CPU
Tensor<float, 2> result(M, N);
gpuMemcpy(result.data(), result_data, result_bytes, gpuMemcpyDeviceToHost);

// freed GPU memory
gpuFree((void *)A_data);
gpuFree((void *)B_data);
gpuFree((void *)result_data);

return result;
}
```

粗略地说，在 GPU 上运行与使用 `Eigen::ThreadPoolDevice` 并行运行有某种相似之处。使用 CUDA，我们需要改用 `Eigen::GpuDevice`：

```
Eigen::GpuStreamDevice stream;
Eigen::GpuDevice gpu_device(&stream);
Eigen::array<Eigen::IndexPair<int>, 1> dims = {Eigen::IndexPair<int>(1, 0)};
gpu_result.device(gpu_device) = A_on_GPU.contract(B_on_GPU, dims);
```

明显的区别在于，使用 `Eigen::GpuDevice` 时，我们还需要（分配并）释放 GPU 内存。

如果你的机器上有一块带有 CUDA 的 NVIDIA GPU，你可以尝试使用如下代码来运行这一过程：

```
Tensor<float, 2> run_cpu_contraction(const Tensor<float, 2> &A, const Tensor<float, 2> &B)
{
Eigen::array<Eigen::IndexPair<int>, 1> dims = {Eigen::IndexPair<int>(1, 0)};
Tensor<float, 2> expected = A.contract(B, dims);
return expected;
}

int main()
{
srand((unsigned int) time(0));

printCudaVersion();

const int S = 256;

Tensor<float, 2> A(S, S);
Tensor<float, 2> B(S, S);
A.setRandom();
B.setRandom();

auto expected = run_cpu_contraction(A, B);

auto tensor = run_gpu_contraction(A, B);

Tensor<float, 2> diff = (expected - tensor).abs();

Tensor<float, 0> max_diff = diff.maximum();
Tensor<float, 0> mean_diff = diff.mean();

std::cout << "\nmax_diff is « << max_diff << "\n\n";
std::cout << "mean_diff is « << mean_diff << "\n\n";

auto start_cpu = high_resolution_clock::now();

for (int i = 0; i < 100; ++i) {
run_cpu_contraction(A, B);
}

auto stop_cpu = high_resolution_clock::now();

auto duration_cpu = duration_cast<milliseconds>(stop_cpu - start_cpu);

std::cout << "Tensor size is (" << S << "x" << S << ")\n\n";
std::cout << "Running on CPU took " << duration_cpu.count() << " milliseconds.\n";

auto start_cuda = high_resolution_clock::now();

for (int i = 0; i < 100; ++i) {
run_gpu_contraction(A, B);
}

auto stop_cuda = high_resolution_clock::now();

auto duration_cuda = duration_cast<milliseconds>(stop_cuda - start_cuda);

std::cout << "Running on GPU took " << duration_cuda.count() << " milliseconds.\n";

return 0;
}
```

首先，让我们构建这段代码：

![](images/Figure_10.18.png)

**图 10.18：构建 CUDA 示例**

一旦运行，程序会输出类似如下的内容：

![](images/Figure_10.19.png)

**图 10.19：运行 CUDA 示例（张量 256×256）**

这一结果展示了在 GPU 上运行收缩所带来的可观收益。在我的机器上，使用一块 RTX 3050 GPU 带来的执行速度大约快了 250 倍。

在 GPU 上进行密集计算要比在 CPU 上运行快得多。值得注意的是，在 CPU 与 GPU 之间交换数据的开销同样意味着时间成本。例如，将上一个例子改用大小为 (8×8) 的更小张量重新运行，会得到如下输出：

![](images/Figure_10.20.png)

**图 10.20：运行 CUDA 示例（张量 8×8）**

注意，在使用 8×8 的小张量时，GPU 的总时间反而大于 CPU 时间。总而言之，最终性能取决于数据总线吞吐量（data bus throughput）、GPU 速度、用于计算该操作的数据大小，以及 GPU 的可用内存。

> **注：**在真实项目中，由于时间收益极其可观，我们大多是在 GPU 上执行计算的。

#### 降低内存占用

内存拷贝是 C++ 开发中一个常见的关注点。在训练深度学习模型时，我们将海量数据与运行在计算图之上的高处理算法结合在一起。在一层中计算数据、然后将这些数据全部传递给下一层的做法看似直观，却通常会拖慢整体性能。

要达成一流的性能，我们必须遵循一些准则：

```
Delay the computation as much as possible: Eigen has a lazy evaluation mechanism that evaluates the computation only when the operation is assigned to a real tensor. For example, the following code is not optimal:
// 不好的做法
Eigen::Tensor<float, 2> C = A.contract(B, dims);
Eigen::Tensor<float, 2> D = C + another_tensor;
```

事实上，`A.contract(B, dims)` 的结果表达式并不是一个张量，而是一个知道如何计算张量 `A` 和 `B` 之间收缩的延迟（lazy）求值张量运算。如果我们将它赋给一个实际的张量（即把 `C` 定义为 `Eigen::Tensor<float, 2>`），该运算就会在必要之前被过早地求值。一种更好的替代方案是将 `C` 定义为一个 `auto` 变量，如下所示：

```
// 最佳做法
auto C = A.contract(B, dims);
Eigen::Tensor<float, 2> D = C + another_tensor;
```

在这最后一段代码中，`C` 存储的不是张量，而是一个延迟求值的收缩运算。`C` 只会在与 `another_tensor` 求和时才会被求值。遵循这种做法可以让 Eigen 以最优方式计算 `C` 以及 `C + another_tensor`。

- 数据只计算一次：这一点看似显而易见，但有时由于前面解释的 Eigen 延迟求值机制，我们并不容易知道数据究竟何时已经被求值、何时尚未求值。请仔细检查代码，避免任何不必要的重复计算。
- 不要移动数据，而是传递指针：移动大量数据会消耗处理时间、辅助内存和寄存器。在执行高负载计算时，应尽可能避免移动数据。实现这一目标的一种方式是，将数据保存在安全的存储中，并向使用者传递指针（或引用）。
- 数据只分配一次：分配数据会消耗重要的系统资源。如果你有一个巨大的张量，例如在循环内部被多次重新分配，那就把它移到更高一层的 scope 中，只预先分配一次。

编写高性能的张量代码有时会演变成一场猫鼠游戏，涉及各种不同的策略与手段。请记住，在实现任何优化之前都要准备好测试用例，以确保改进确实没有破坏任何东西。

### 将各项改进协同运用

让我们使用一些推荐的改进来编写一版新的反向传播。

#### 避免分批矩阵乘法

如前所述，在训练使用 softmax 与交叉熵损失的模型时，计算完整的 BMM 代价高昂且是可以避免的。要避免 BMM，我们只需要修改 `gradient()` 函数，如下所示：

```
template <typename Device, typename T>
auto gradient(Device &device, const Eigen::Tensor<T, 2> &dC_dZ,
const Eigen::Tensor<T, 2> &input, const Eigen::Tensor<T, 2> &W,
bool propagate = true)
{
const int batch_size = input.dimension(0);

// calculating grad
const Eigen::array<Eigen::IndexPair<T>, 1> product_dims_0_0 = {Eigen::IndexPair<T>(0, 0)};
Eigen::Tensor<T, 2> dC_dW(W.dimension(0), W.dimension(1));
dC_dW.device(device) = input.contract(dC_dZ, product_dims_0_0);
Eigen::Tensor<T, 2> grad = dC_dW / dC_dW.constant(batch_size);

// calculating the error propagation dC_dY for the previous layer
const Eigen::array<Eigen::IndexPair<T>, 1> product_dims_1_1 = {Eigen::IndexPair<T>(1, 1)};
Eigen::Tensor<T, 2> downstream;
if (propagate) {
downstream = Eigen::Tensor<T, 2>(dC_dZ.dimension(0), W.dimension(0));
downstream.device(device) = dC_dZ.contract(W, product_dims_1_1);
}

return std::make_tuple(grad, downstream);
}
```

注意，我们不再调用 `batched_matrix_multiplication()`。梯度被直接计算出来，从而避开了这一昂贵的操作。另外请注意，`gradient()` 现在接收的参数变成了 `dC_dZ` 而非 `dC_dY`。因此，`dC_dZ` 是由 `backward()` 计算出来的，如下所示：

```
template <typename Device, typename T>
auto backward(Device &device, const Tensor<T, 2> &TRUE,
const Tensor<T, 2> &X,
const Tensor<T, 2> &Z0, const Tensor<T, 2> &Z1, const Tensor<T, 2> &Z2,
const Tensor<T, 2> &Y0, const Tensor<T, 2> &Y1, const Tensor<T, 2> &Y2,
const Tensor<T, 2> &W0, const Tensor<T, 2> &W1, const Tensor<T, 2> &W2)
{

const int batch_size = TRUE.dimension(0);

// First step, calculating the output loss gradient dC_dZ2
Tensor<T, 2> dC_dZ2 = Y2 - TRUE;
// second step: calculating weight gradients
ReLU relu;
auto [grad2, dC_dY1] = gradient(device, dC_dZ2, Y1, W2);

auto dY_dZ1 = relu.derivative(device, Y1);
Eigen::Tensor<float, 2> dC_dZ1(dY_dZ1.dimension(0), dY_dZ1.dimension(1));
dC_dZ1.device(device) = dC_dY1 * dY_dZ1;

auto [grad1, dC_dY0] = gradient(device, dC_dZ1, Y0, W1);

auto dY_dZ0 = relu.derivative(device, Y0);
Eigen::Tensor<float, 2> dC_dZ0(dY_dZ0.dimension(0), dY_dZ0.dimension(1));
dC_dZ0.device(device) = dC_dY0 * dY_dZ0;

auto [grad0, _]      = gradient(device, dC_dZ0, X,  W0, false);

return std::make_tuple(grad0, grad1, grad2);
}
```

`dC_dZ2` 是利用 softmax-交叉熵技巧（softmax-cross entropy trick）得到的：

```
// First step, calculating the output loss gradient dC_dZ2
Tensor<T, 2> dC_dZ2 = Y2 - TRUE;
// second step: calculating weight gradients
ReLU relu;
auto [grad2, dC_dY1] = gradient(device, dC_dZ2, Y1, W2);
```

类似地，`dC_dZ1` 和 `dC_dZ0` 是利用激活函数的逐系数特性计算出来的：

```
auto dY_dZ1 = relu.derivative(device, Y1);
Eigen::Tensor<float, 2> dC_dZ1(dY_dZ1.dimension(0), dY_dZ1.dimension(1));
dC_dZ1.device(device) = dC_dY1 * dY_dZ1;

auto [grad1, dC_dY0] = gradient(device, dC_dZ1, Y0, W1);

auto dY_dZ0 = relu.derivative(device, Y0);
Eigen::Tensor<float, 2> dC_dZ0(dY_dZ0.dimension(0), dY_dZ0.dimension(1));
dC_dZ0.device(device) = dC_dY0 * dY_dZ0;

auto [grad0, _]      = gradient(device, dC_dZ0, X,  W0, false);
```

> **注：**这两种策略已在本章前面讨论过，重点在于避免分批矩阵乘法。

重新检查这段代码时，同样值得注意的是它使用了自定义设备（custom devices）来执行那些代价高昂的计算。例如，在 forward() 的计算中：

```
ReLU relu;
static Eigen::Tensor<T, 2> Z0(batch_size, W0.dimension(1));
Z0.device(device) = X.contract(W0, contract_dims);
Eigen::Tensor<T, 2> Y0 = relu.evaluate(device, Z0);
```

这段代码旨在使用诸如 CUDA 设备或多线程池设备之类的高性能设备来计算乘积。在我们的例子中，我们使用的是一个线程池：

```
const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice device(&tp, threads);
```

这两项改进，即避免分批矩阵乘法与使用并行计算，从根本上提升了算法的吞吐率（throughput）。请看下面的输出：

![](images/Figure_10.21.png)

**图 10.21：运行改进后的反向传播版本**

正如预期的那样，最终结果比之前那个朴素的版本快得惊人，而且在准确率方面没有任何性能下降。

现在的问题是：我们还能做得更好吗？这一训练可以通过多种方式来改进。例如，我们可以实现动量（momentum）或加入偏置（bias），这可能会带来更低的最终损失和更高的准确率。使用诸如 Adam 和 RMSprop 之类的优化器必定能提升模型的性能。

当下最值得思考的重要问题之一，是这些结果是否足以用于估计模型在新数据上的表现：这个模型在未被其用于训练的数据上表现如何？模型的真实效用以及模型选择（model selection）技术将在后续章节中介绍。

## 本章小结

在本章中，我们学习了如何通过扩展梯度下降来实现反向传播算法，以应对模型具有多个层的情况。

我们了解到，计算某些梯度（尤其是激活函数的误差传播）会引入一项被称为分批矩阵乘法的昂贵操作，从而大幅降低算法的效率。我们也了解到，在大多数情况下，我们可以克服这一问题，从而实现更快的执行。最后，我们将这些思想应用于使用 MNIST 数据集训练一个模型。

这是我们训练深度模型的第一步。在下一章中，我们将学习训练如何受到两个关键问题的影响：过拟合（overfitting）与欠拟合（underfitting）。

## 练习

1. 修改训练 MNIST 的示例，使用一个至少包含六个内层的更深的网络。增加更多的层会从时间、损失和准确率方面对最终模型性能产生怎样的影响？

2. 再次使用本章介绍的示例，将前两个隐藏层以及输出层中的 ReLU 激活函数替换为 sigmoid 激活函数。做出这一改动的实际后果是什么？

## 参考文献

[1] Paul Vicol, autograd tutorial, 2017. Available at **https://www.cs.toronto.edu/~rgrosse/courses/csc321_2017/tutorials/tut4.pdf**

[2] Andrej Karpathy, Yes you should understand backprop, 2016. Available at **https://karpathy.medium.com/yes-you-should-understand-backprop-e2f06eab496b**

[3] Threading Building Blocks, available at **https://www.intel.com/content/www/us/en/developer/tools/oneapi/onetbb.html**

[4] OpenMP, available at https://www.openmp.org/

[5] Boost Thread Pool, available at **https://www.boost.org/doc/libs/1_77_0/doc/html/boost_asio/reference/thread_pool.html**

[6] Krizhevsky, Sutskever, and Hinton - ImageNet Classification with Deep Convolutional Neural Networks.


# 第 11 章　欠拟合、过拟合与正则化

## 引言

本章介绍正则化，这是深度学习中的一个基础主题，关注于寻找泛化良好的模型，也就是能够表现数据规律性的模型，即便是未用于其训练的数据也不例外。在本章中，我们讨论为何仅使用代价函数最小化不足以获得实用、有用的模型。通过五个可复现的实验，我们学习两个最重要的建模问题：欠拟合与过拟合，并重点介绍如何识别并缓解它们。

## 本章结构

以下是本章路线图：

- 本章中的实验
- 理解模型选择
- 实验 1：从数据拟合多项式
- 理解欠拟合
- 理解过拟合
- 理解正则化
- 实验 2：一个过拟合的模型
- 实验 3：以惩罚项作为正则化
- 实验 4：数据增强
- DropOut
- 实验 5：DropOut 示例

## 学习目标

读完本章后，你将知道如何通过比较模型在训练数据和验证数据上的表现来识别好模型与坏模型。这将帮助你判断你的模型是否适合被选中，以及当模型未如预期工作时该怎么做。读完本章后，你还将知道如何实现深度学习中最重要的几种正则化技术。

## 本章中的实验

本章包含五个实验：

| ID（编号） | Description（描述） |
|---|---|
| Exp-11.1 | 从数据拟合多项式 |
| Exp-11.2 | 一个过拟合的模型 |
| Exp-11.3 | 以惩罚项作为正则化 |
| Exp-11.4 | 数据增强 |
| Exp-11.5 | DropOut 示例 |

**表 11.1：本章实验列表**

## 理解模型选择

到目前为止，在本书中我们已经学习了如何使用代价函数最小化的策略来训练模型。从那时起，我们唯一的选择标准一直相当直接：找到在给定训练集上代价最小的模型。因此，如果我们有两个不同的模型并需要选择其中一个，我们就选择训练损失最低的那个模型。

正如我们很快将看到的，仅使用代价最小化这一标准来选择模型，往往会导致只能记住训练数据的劣质模型，这种现象被称为过拟合。

## 实验 1：从数据拟合多项式

本实验引入一个经典示例 [1]，内容是用不同次数的多项式去拟合数据。这个简单但有力的示例说明了模型规模如何影响模型的实际效用，为判断什么是数据规律性捕捉能力上的"好"模型或"坏"模型提供了宝贵的洞见。我们先简要回顾一下多项式是什么。

### 多项式

考虑如下方程：

![eq](images/eq114.jpg)

这个方程表示一个多项式函数。多项式是由形如![eq](images/eq213.jpg)的项之和定义的函数，其中![eq](images/eq310.jpg)是一个称为系数的实数，而![eq](images/eq313.jpg) ≥ 0 是一个非负整数，称为指数。请看以下示例：

![eq](images/eq410.jpg)

在多项式中，最大指数有一个特殊的名称，称为多项式的次数。因此，第一个示例是一个 3 次多项式（因为 3 是 *x* 的最大指数）。第二个是 5 次多项式，第三个是 1 次，最后一个为 4 次。

### 从数据拟合多项式

从数据拟合多项式，意味着给定一组数对 (x, y(x)) 来求出多项式的系数。注意，一个 *n* 次多项式![eq](images/eq510.jpg)有 *n*+1 个系数![eq](images/eq610.jpg)。由于多项式很简单，我们不必使用迭代算法（如反向传播），而是可以通过求解如下线性方程组更直接地求出系数：

![eq](images/eq710.jpg)

由于我们拥有 *m* 个数对 *(x, y(x))*，我们可以使用矩阵分解来求解这个方程组。幸运的是，Eigen 提供了一组内建的线性求解器 [3]，例如 `householderQr`，可用于求解此类方程组，如下所示：

```
Eigen::VectorXd fit_polynom(Eigen::VectorXd& X, Eigen::VectorXd& Y, int degree) {
Eigen::MatrixXd terms = Eigen::MatrixXd::Ones(X.size(), degree + 1);
for (int i = 1; i <= degree; ++i)
terms.col(i) = terms.col(i - 1).cwiseProduct(X);
}
auto solver = terms.householderQr();
auto coeffs = solver.solve(Y);
return coeffs;
}
```

我们可以使用这个简单的函数用不同次数来拟合数据的多项式。现在，让我们定义实验所用的数据。

### 设置实验数据

在本示例中，我们将使用如下合成数据：

![](images/Figure_11.1.png)

**图 11.1：实验所用的合成数据集**

该数据在区间 x = [0, 1] 上通过公式![eq](images/eq810.jpg)![eq](images/eq8.1.jpg)*,* 生成，其中 *N* 是正态分布。在此，*N* 的作用类似于高斯误差。在 C++ 中，这些合成数据可以按如下方式生成：

```
#include <random>

auto generate_synthetic_data = [&](int size = 10, double noise_dev = 0.3) {
std::random_device rd {};
long seed = 900027959;
std::mt19937 rng(seed);
srand((unsigned int) seed);
std::cout << "seed: " << seed << "\n\n";

std::uniform_real_distribution<double> uniform_distro(0, range);
Eigen::VectorXd X = Eigen::VectorXd::Zero(size).unaryExpr([&](double){return uniform_distro(rng);});
std::sort(std::begin(X), std::end(X));

Eigen::VectorXd G = X.unaryExpr([&](double x){return sin(2.*M_PI*x);});

std::normal_distribution<double> normal_distro(0, noise_dev);
Eigen::VectorXd NOISE = Eigen::VectorXd::Zero(size).unaryExpr([&](double){return normal_distro(rng);});

Eigen::VectorXd TRUE = G + NOISE;

return std::make_pair(X, TRUE);
};
```

注意，由于我们声明了 `int size = 10`，默认情况下我们恰好生成 10 个数对。一旦手头有了数据，让我们用它来拟合不同的多项式：

```
int main(int, char**)
{
double range = 1.;
const auto [X, TRUE] = generate_synthetic_data();
std::vector<int> poly_degrees{1, 2, 3, 4, 5, 6, 7, 8, 9};
Eigen::MatrixXd results = Eigen::MatrixXd::Zero(11, poly_degrees.size());
Eigen::VectorXd input = Eigen::VectorXd::LinSpaced(results.rows(), 0., range);

for (unsigned i = 0; i < poly_degrees.size(); ++i)
{
int degree = poly_degrees[i];
auto params = fit_polynom(X, TRUE, degree);
auto Y = eval(params, input);
results.col(i) = Y;
}

Eigen::IOFormat formatter(4, 0, "\t", "\n", "", "");
for (int degree : poly_degrees) std::cout << "degree " << degree << "\t";
std::cout << "\n" << results.format(formatter) << "\n\n";

return 0;
}
```

这段代码使用正弦函数生成的合成数据来拟合 9 个不同次数的多项式（1、2、3、…、9 次）。运行它，我们得到如下输出：

![](images/Figure_11.2.png)

**图 11.2：多项式逼近的预测结果**

每一列表示相应多项式在输入数据上的推理结果。问题是：哪个多项式"最好"？也就是说，哪个多项式对训练数据拟合得最好？

仅通过观察表格数据来回答这些问题并不容易。正如下一节所示，有一个更好的替代方案。

### 选择最佳模型

评估模型有两个不错的替代方案：绘制结果（也称为数据可视化）以及比较它们的评价指标。为了说明这两种方法，让我们可视化每个模型的性能及其相应的均方误差（MSE）：

![](images/Figure_11.3.png)

**图 11.3：比较各多项式逼近**

每个图表显示一条表示原始正弦函数的虚线曲线、表示训练数据的点，以及由彩色实线表示的模型曲线。现在，让我们评估结果。

### 欠拟合

查看前两个模型，即 1 次和 2 次多项式，我们意识到它们对训练数据的拟合很差，达到了相当高的 MSE 值：

![](images/Figure_11.4.png)

**图 11.4：评估 1 次和 2 次多项式拟合**

这两个多项式甚至无法粗略地表示原始正弦曲线。通常说这两个模型欠拟合了训练数据，即便对用于训练它们的数据也无法提供任何良好的逼近。

> **注：在欠拟合中，模型即便在训练数据上也无法提供良好的预测。**

在真实项目中，我们会丢弃这样的模型。欠拟合的模型毫无用处，只能作为其他模型的参考。

### 过拟合

另一方面，存在高阶多项式，例如 7、8、9 次多项式，如下所示：

![](images/Figure_11.5.png)

**图 11.5：评估高阶多项式拟合**

这些模型给出的 MSE 值非常低，几乎完美地拟合了训练数据。事实上，9 次多项式能够经过训练样本中的每一个点。

这里的陷阱在于，仅考虑代价函数最小化时，9 次模型是完美拟合。然而实际上，这个模型是最糟糕的模型之一。

由于我们知道原始正弦函数（用于生成合成训练数据的函数），我们可以轻易地识别出高阶多项式未能表示原始数据分布，在原始生成曲线周围剧烈振荡。这被称为过拟合。参见下图：

![](images/Figure_11.6.png)

**图 11.6：将 9 次多项式拟合与原始正弦曲线比较**

> **注：在过拟合中，尽管模型在训练数据上取得了很高的性能，但它无法很好地表示数据中的规律性。**

因此，过拟合的模型在其未用于训练的数据上表现非常差。我们可以通过对新数据应用相同的模型来轻松检查这一问题。例如，让我们使用相同的正弦函数和高斯噪声生成另一组点，并查看高阶多项式对它们的逼近程度：

![](images/Figure_11.7.png)

**图 11.7：将高阶多项式拟合与新数据比较**

两张图及各自的 MSE 值都表明，7、8、9 次多项式可悲地未能表示新数据。事实上，将高阶模型与未用于其训练的数据比较，可以观察到它们甚至几乎无法逼近新样本。因此，使用新数据计算的 MSE 值非常高。

这最后一个结果表明，尽管高阶模型在训练数据上取得了非常好的性能，但它们实际上对预测未见数据毫无用处。

> **注：我们说一个过拟合的模型泛化不佳。**

我们刻意从两端开始分析，即最低次和最高次的多项式。现在，让我们看看中间的模型。

### 选择良好模型

观察多项式的图，我们可以发现 3 次和 4 次多项式在训练数据上取得了较小的 MSE 值，并且相当好地逼近了原始正弦函数，如下所示：

![](images/Figure_11.8.png)

**图 11.8：评估 3 次和 4 次多项式拟合**

事实上，它们看起来很有希望。然而，它们在新数据上的表现如何？让我们看看：

![](images/Figure_11.9.png)

**图 11.9：将 3 次和 4 次多项式拟合与新数据比较**

尽管性能有所下降，它们在新数据（即未用于训练它们的数据）上仍然大致工作良好。在真实场景中，我们应当在模型选择步骤中挑选这两个模型之一（或两者）。

> **注：此例说明模型中的参数数量是决定模型质量的一个关键因素。**

如果我们使用参数过多的模型，模型很可能会过拟合训练数据。由于过拟合的模型仅在训练数据上表现良好，它对进一步使用毫无用处。

> **注：过拟合的模型毫无用处。**

另一方面，参数过少的模型容易导致欠拟合，即便在训练数据上也无法达到最低限度的良好性能。

> **注：欠拟合的模型同样毫无用处。**

找到合适的模型规模是开发机器学习模型时最关键的步骤之一。让我们了解其他相关方面，以识别和避免过拟合与欠拟合。

## 理解欠拟合

在欠拟合中，训练误差很高。这意味着建模中更早的某个环节没有正常工作。欠拟合的常见原因有：

- 数据质量问题：数据中的高噪声、冲突、缺失变量、离群值，以及其他以数据为中心的问题，会影响模型捕捉底层模式的能力。即便数据编码了可识别的模式，类别不平衡等问题也会使训练变得困难，导致模型对一个或多个类别欠拟合。特征工程与数据准备可能会有帮助。然而在某些情况下，你最终需要获取更多数据或重新思考整个系统。
- 超参数调优：因糟糕的超参数选择而导致欠拟合最常见的例子是学习率过小。如果学习率太小，算法需要过多轮次才能到达最小点，常常在找到良好逼近之前就停止，或陷入局部最小值。另一个常见问题是糟糕的参数初始化，使算法从离合适最小值过远的地方开始。事实上，所有超参数的选择都可能导致欠拟合。
- 低容量模型：正如上一个示例所指出的，参数不足的模型无法充分表示数据的规律性。尽管解决方案可能很简单（增加参数数量），但由于底层硬件的实际限制，在真实环境中这往往难以实现。
- 实现错误：算法开发者总是容易出错，最终可能引入或简单或复杂的缺陷，比如在缩并（contraction）中混合不同维度。由于通常运算量巨大且存在内在随机性，在深度学习代码中检测和修复缺陷通常很困难。考虑重读第 3 章"测试深度学习代码"以了解如何降低缺陷影响模型结果的概率。
- 训练方法错误：训练例程也可能导致欠拟合。例如，忘记打乱数据会引入某种顺序偏差，影响训练方案。下一章将涵盖训练例程，并阐明如何使你的训练不受方法性错误的影响。

更常见的建模挑战是避免欠拟合。一旦模型在训练数据上取得了不错的性能，我们就必须对抗过拟合，如下文所述。

## 理解过拟合

一个过拟合的模型在训练数据上表现非常好，但在未见数据上表现很差。因此，仅观察训练性能是不可能检测到过拟合的。确认模型是否过拟合的唯一方法是使用另一个未用于训练模型的数据集。该数据集通常被称为验证数据。

模型在验证数据上的性能是对模型在新数据上性能的估计，也称为泛化能力或泛化性能。

> **注：使用不同的数据集评估模型至关重要，因为这提供了模型在生产环境中真实性能的良好估计。**

当然，该估计的好坏取决于验证数据在多大程度上很好地代表了未来数据的分布。

> **注：使用来自验证数据集的数据来训练模型是有史以来最基础的方法性错误之一。**

验证模型用于检测过拟合。我们能做些什么来降低模型过拟合数据的概率？最常见的过拟合来源如下：

- 数据记录过少：过拟合最常见的来源是用于训练的数据稀缺。如果模型只有少量样本可供训练，很难判断它看到的是一种模式还是仅看到了某个特定样本。修复此问题很简单：更多数据。在实践中，获取新数据涉及成本，或者在该现象本身罕见时不可行。在这种情况下，数据增强可能会有帮助。
- 高维数据：数据维度越高，训练所需的数据就越多。高维数据给建模引入了若干挑战，这是一个通常被称为维数灾难的问题。再次强调，更多数据可以帮助模型避免过拟合，但不限于此。你必须检查特征，尽可能降低数据空间。最简单的检查是属性变化。一个不发生变化的特征（例如图像中始终同色的某个区域）是毫无用处的。像主成分分析（PCA）或自编码器之类的技术可以自动提供数据的压缩版本。这些压缩版本通常被称为嵌入（embeddings）。
- 参数过多的模型：在多项式回归示例中，我们了解到次数过多的多项式容易过拟合。这在层数过多或权重矩阵不必要地庞大的神经网络中也会发生。如果你的模型过拟合了，减小模型规模是首先要做的事之一。
- 训练模型时间过长：训练模型的一个好比喻是烹饪。如果你把蛋糕烤太久，很可能会把整个东西弄糟，最终手上是一团无用的焦糊物，浪费了时间和原料。训练模型大致也是如此。对模型拟合过多轮次可能导致一个过拟合数据的模型。在本章后面，我们将学习一种早停技术来帮助我们避免此类情形。
- 超参数过度调优：除了总轮次数之外，其他超参数也可能导致得到过拟合的模型。一般来说，更大的批大小会降低过拟合的概率。

避免过拟合的核心关注点是降低泛化误差。解决这一问题的各种方法集合被称为正则化，如下节所述。

## 理解正则化

本书所涵盖的算法（大多是深度学习算法）在将模型拟合训练数据方面非常强大。然而，在开发新模型时，主要关注的不是拟合而是泛化。换言之，开发良好模型的真正挑战在于找到在将来未见数据上表现良好的模型。

> **注：这种在先前未知数据上良好表现的能力，正是一个模型真正效用之所在。**

实现良好的泛化并不容易。在多项式拟合实验中，我们事先知道了生成函数的公式。在真实问题中，我们手头没有这一关键信息。事实上，这里有两个关键问题：

- 我们如何判断一个模型是否过拟合？
- 一旦我们知道模型过拟合了，能做些什么来修复它？

第一个问题的答案很简单：我们留出一小部分数据子集来检查模型在其上的性能。这部分数据子集通常被称为验证数据集，决不能以任何方式用于训练模型。一个在训练数据上表现良好但在验证数据上表现很差的模型，强烈暗示过拟合，通常应被丢弃。如果我们所有的模型都在过拟合，我们就需要找到避免它的方法。正则化有一套广泛的方法来帮助我们避免过拟合的模型。根据《深度学习》一书 [2]：

*Regularization is any modification we make to a learning algorithm that is intended to reduce its generalization error but not its training error.*

我们可以将正则化方法归纳为四类：

- 修改代价函数以惩罚不良模型：这是 L1 和 L2 正则化的情况，其中权重本身被直接纳入代价函数的计算中。
- 修改数据：增加更多数据通常是修复过拟合模型的最佳方法。然而，获取更多数据往往并不容易，甚至根本无法获取。正如本章后面所讨论的，使用数据增强可能会有帮助。其他数据质量问题也可以被处理，例如离群值去除。
- 修改网络拓扑：这种方法通常在训练期间断开一些权重或神经元。最流行的例子是 DropOut。
- 修改训练方案：这是一类杂项方法。例如，我们可以使用早停在模型开始过拟合数据时终止训练。我们也可以使用批量来训练模型，这客观上降低了过拟合。

我们将在接下来的小节中讨论这些方法，其中过拟合以及若干正则化方法将通过实际实验加以说明。

## 实验 2：一个过拟合的模型

第一个实验使用多项式来说明模型规模与其性能之间的关系。本实验使用一个真实的神经网络来说明过拟合如何在这些模型中发生。

### 定义模型

下图表示本实验所用的模型：

![](images/Figure_11.10.png)

**图 11.10：本实验所用的模型**

这个简单模型仅由三个全连接层组成：

- 输入层有 784 个输入神经元和 512 个输出神经元。
- 隐藏层有 512 个输入神经元和 64 个输出神经元。
- 输出层，一个带有 64 个输入神经元和 10 个输出神经元的 softmax 层。

我们计划用 MNIST 训练这个网络。因此，我们必须使输入神经元的数量与 MNIST 记录的大小（*28x28 = 784*）相匹配，并使网络输出与 MNIST 中的类别数（表示数字 0 到 9 的十个类别）相匹配。

以下类实现了这个模型：

```
template <typename Device>
class Model {

public:

Model(Device &device, const int hidden_layer_size) {

Tensor_2D W1(28*28, hidden_layer_size);
glorot_uniform_initializer(rng, W1);
dense_1 = new DenseLayer(device, W1, new ReLU<2>());

Tensor_2D W2(hidden_layer_size, 64);
glorot_uniform_initializer(rng, W2);
dense_2 = new DenseLayer(device, W2, new ReLU<2>());

Tensor_2D WC(64, 10);
glorot_uniform_initializer(rng, WC);
output_layer = new SoftmaxCrossEntropyLayer(device, WC);
}

//...

private:
DenseLayer<Device> *dense_1;
DenseLayer<Device> *dense_2;
SoftmaxCrossEntropyLayer<Device> *output_layer;
};
```

将该模型实现为一个类非常方便。我们可以通过实现以下三个方法来定义模型的行为：

```
void forward(const Tensor_2D &input) {
dense_1->forward(input);
dense_2->forward(dense_1->get_output());
output_layer->forward(dense_2->get_output());
}

void backward(const Tensor_2D &upstream) {
output_layer->backward(upstream, true);
dense_2->backward(output_layer->get_downstream(), true);
dense_1->backward(dense_2->get_downstream(), false);
}

void update(const float learning_rate, int epoch) {
dense_1->update(learning_rate, epoch);
dense_2->update(learning_rate, epoch);
output_layer->update(learning_rate, epoch);
}
```

训练这个模型需要遍历数据集并调用 forward()、backward() 和 update()。这在以下代码中实现：

```
template <typename MODEL>
void training(MODEL &model, const Tensor_2D &training_images, const Tensor_2D &training_labels,
const Tensor_2D &validation_images, const Tensor_2D &validation_labels,
const int MAX_EPOCHS, float learning_rate) {

CategoricalCrossEntropy cost_fn;

int epoch = 0;
while (epoch < MAX_EPOCHS)
{

auto begin = high_resolution_clock::now();

model.forward(training_images);
model.backward(training_labels);
model.update(learning_rate, epoch);

auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);

auto training_pred = model.predict(training_images);
float training_loss = cost_fn.evaluate(training_labels, training_pred);
float training_acc = accuracy(training_labels, training_pred);

auto validation_pred = model.predict(validation_images);
float validation_acc = accuracy(validation_labels, validation_pred);
float validation_loss = cost_fn.evaluate(validation_labels, validation_pred);

std::cout
<< "epoch:\t" << epoch << "\t"
<< "took:\t" << duration.count() << " mills\t"
<< "\ttraining_loss:\t" << training_loss
<< "\ttraining_acc:\t" << training_acc
<< "\tvalidation_loss:\t" << validation_loss
<< "\tvalidation_acc:\t" << validation_acc
<< "\n";

epoch++;

}

}
```

这段代码的关键部分是在循环内部对模型的调用：

```
while (epoch < MAX_EPOCHS)
{

model.forward(training_images);
model.backward(training_labels);
model.update(learning_rate, epoch);

//...
}
```

如你所知，我们在这里使用的是反向传播。因此，对于每一轮次，我们都在执行前向、反向和更新的步骤。

模型已就绪。让我们检查一下训练要使用的数据。

### 加载数据

本实验背后的想法是说明一个过拟合的模型。因此，我们将仅使用 MNIST 的一个非常小的子集来训练模型。请看下面我们是如何加载数据的：

```
std::tuple<Tensor_2D, Tensor_2D, Tensor_2D, Tensor_2D>
load_data(long int training_instances, long int validation_instances) {
auto [training_images, training_labels, validation_images, validation_labels] = load_mnist("data/mnist", rng);

// getting slice of data
Eigen::array<Eigen::Index, 2> zero_offset = {0, 0};
Eigen::array<Eigen::Index, 2> training_x_extents = {training_instances, 784};
Eigen::array<Eigen::Index, 2> training_y_extents = {training_instances, 10};
Eigen::array<Eigen::Index, 2> validation_x_extents = {validation_instances, 784};
Eigen::array<Eigen::Index, 2> validation_y_extents = {validation_instances, 10};

Eigen::Tensor<float, 2> training_x_ds = training_images.slice(zero_offset, training_x_extents);
Eigen::Tensor<float, 2> training_y_ds = training_labels.slice(zero_offset, training_y_extents);

Eigen::Tensor<float, 2> validation_x_ds = validation_images.slice(zero_offset, validation_x_extents);
Eigen::Tensor<float, 2> validation_y_ds = validation_labels.slice(zero_offset, validation_y_extents);

auto result = std::make_tuple(training_x_ds, training_y_ds, validation_x_ds, validation_y_ds);

return result;
}
```

我们这样调用这个函数：

```
auto [training_images, training_labels, validation_images, validation_labels] = load_data(100, 2000);
```

如所见，我们仅加载了 100 个训练样本和 2000 个验证样本。模型能够从仅 100 张图像中学习吗？答案在下一步中。

### 训练模型

我们可以通过以下程序来执行训练：

```
int main(int, char **)
{

auto [training_images, training_labels, validation_images, validation_labels] = load_data(100, 2000);
std::cout << "Data loaded!\n";

std::cout << "training_images dims: " << training_images.dimensions() << "\n";
std::cout << "training_labels dims: " << training_labels.dimensions() << "\n";
std::cout << "validation_images dims: " << validation_images.dimensions() << "\n";
std::cout << "validation_labels dims: " << validation_labels.dimensions() << "\n";

const int MAX_EPOCHS = 500;
const float learning_rate = 0.01f;

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice device(&tp, threads);

Model model(device, 512);
training(model, training_images, training_labels, validation_images, validation_labels, MAX_EPOCHS, learning_rate);

return 0;
}
```

运行这段代码并将输出结果绘制成图，得到如下图表：

![](images/Figure_11.11.png)

**图 11.11：一个过拟合模型的训练与验证损失**

这里首先要注意的是，训练损失低于验证损失。这并不是一个问题。由于我们是使用训练数据来拟合模型，训练数据集上计算出的损失低于验证数据集上获得的损失是合理的。

这里真正的问题是，与训练损失相比，验证损失非常高。这里另一个非常重要的问题是，验证损失在 epoch 100 之后的某个时刻开始持续上升。这意味着模型在那一点之后正在丧失做出良好预测的能力。训练越久，最终结果越差。

由于验证代价是模型泛化性能的一个合理估计，这种行为表明模型在使用新数据进行预测时表现不会好。

我们可以检查训练与验证的准确率：

![](images/Figure_11.12.png)

**图 11.12：一个过拟合模型的训练与验证准确率**

训练准确率达到了 100%，而验证准确率停留在 72% 以下的某个点。模型很可能是在记忆训练数据集，暗示着过拟合。

正如我们所预期的，仅使用 100 张图像进行训练导致了一个过拟合的模型。过拟合的模型毫无用处，因为如果部署到生产环境中，它很可能表现糟糕。在接下来的小节中，我们将介绍避免过拟合的常用方法。

### 减小模型规模

当我们手头有一个过拟合的模型时，首先要尝试的是减小模型的规模。让我们看看仅使用两层、且隐藏层只有 32 个单元时模型的表现：

```
Model model(device, 32);
training(model, training_images, training_labels, validation_images, validation_labels, MAX_EPOCHS, learning_rate);
```

正如本章第一部分所讨论的，模型越大，越容易过拟合。用这个较小的模型再次运行代码，得到如下性能：

![](images/Figure_11.13.png)

**图 11.13：仅使用 32 个隐藏神经元时的训练与验证损失**

这里首先要注意的是，所取得的验证损失低于之前大模型的验证损失。该模型同样在过拟合，但它仅在 epoch 150 之后才开始。因此，模型取得了更高的准确率，如下所示：

![](images/Figure_11.14.png)

**图 11.14：仅使用 32 个隐藏神经元时的训练与验证准确率**

通过调整模型规模来改善模型性能确实有效。然而，对于一个具有若干层和参数的复杂真实深度模型，要知道其合适的规模并不容易也不现实。我们将在接下来的实验中探索其他能提供类似结果的方法。

### 早停

防止由于训练模型过久而导致性能下降的一个简单方法是早停。通过早停，如果性能不再提升，我们可以终止训练。早停可以以直接的方式实现：

```
float min_validation_loss = std::numeric_limits<float>::max();
int early_stop_count = 0;
const int patience = 5; // setting max tolerance

int epoch = 0;
while (epoch++ < MAX_EPOCHS && early_stop_count < patience)
{

// running the training loop here
// ...

auto validation_pred = model.predict(validation_images);
float validation_loss = cost_fn.evaluate(validation_labels, validation_pred);

if (validation_loss < min_validation_loss) {
min_validation_loss = validation_loss;
early_stop_count = 0;
} else {
early_stop_count++;
}
}
```

运行这段代码得到如下性能：

![](images/Figure_11.15.png)

**图 11.15：使用早停**

在实践中，早停总是被使用。

## 实验 3：以惩罚项作为正则化

惩罚项是一种非常流行的正则化技术，它使用惩罚参数过多的模型这一概念。因此，梯度下降可以利用惩罚信号来自动决定在代价曲面上该往何处走。

有两种常见的基于惩罚的正则化：L1 和 L2。两者工作方式类似，都是向代价函数值中添加一个项（即惩罚项）。L2 使用每个权重二次范数的和：

![eq](images/eq94.jpg)

L1 使用绝对值系数的和：

![eq](images/eq104.jpg)

> **注：我们可以通过使用超参数 λ 来控制这些正则化对训练的影响程度。**

使用本书迄今讨论的微积分规则，我们可以求出使用 L2 正则化的权重更新可以重写为 [5] 如下：

![eq](images/eq115.jpg)

其中 η 是学习率，λ 是正则化超参数，是训练样本的数量，是权重的梯度。

我们可以通过修改全连接层类中的 update() 方法来实现 L1 和 L2 正则化。考虑默认实现：

```
void update(const TYPE learning_rate, int epoch) {

auto weight_update = weight_grad * weight_grad.constant(-learning_rate);

this->weight = this->weight + weight_update;

}
```

我们可以将此方法修改为包含 L2 正则化，如下所示：

```
void update(const TYPE learning_rate, int epoch) {

Tensor_2D weight_update =  weight_grad * weight_grad.constant(-learning_rate);

if (L2_weight_decay_lambda > 0) {
const int batch_size = this->output.dimension(0);
TYPE weight_decay = (learning_rate * L2_weight_decay_lambda / batch_size);
Tensor_2D decay = weight.constant(weight_decay) * this->weight;
weight_update = weight_update - decay;
}
this->weight = this->weight + weight_update;

}
```

现在，我们可以这样设置 L2_weight_decay_lambda：

```
Model(Device &device, const int hidden_layer_size) {
//...
dense_1->set_L2_weight_decay_lambda(10);
dense_2->set_L2_weight_decay_lambda(10);
output_layer->set_L2_weight_decay_lambda(10);
}
```

这一改动之后，再次运行训练得到：

![](images/Figure_11.16.png)

**图 11.16：使用 L2 正则化**

以相同的方式，我们可以继续实现 L1 正则化 [6]：

```
void update(const TYPE learning_rate, int epoch) {

Tensor_2D weight_update = this->weight_grad * this->weight_grad.constant(-learning_rate);

if (this->L1_weight_decay_lambda > 0) {
const int batch_size = this->output.dimension(0);
TYPE weight_decay = (learning_rate * this->L1_weight_decay_lambda / batch_size);
auto signal_decay = this->weight.unaryExpr([](TYPE val){return book::utils::signal(val);});
Tensor_2D decay = signal_decay * this->weight.constant(weight_decay) * this->weight;
weight_update = weight_update - decay;
}

this->weight = this->weight + weight_update;

if (this->use_bias) {
auto bias_update = this->bias_grad * this->bias_grad.constant(-learning_rate);
this->bias = this->bias + bias_update;
}
}
```

类似地设置 L1_weight_decay_lambda 得到：

![](images/Figure_11.17.png)

**图 11.17：使用 L1 正则化**

> **注：同时使用 L1 和 L2 正则化没有问题。**

L1 和 L2 正则化起到迫使权重接近零的作用。因此，它们也被称为权重衰减（weight decay）。

## 实验 4：数据增强

在真实项目中，数据稀缺是过拟合最常见的来源之一。实际上，这是一个真正的问题，因为高质量数据往往成本高昂或无法获取。对于这样的场景，即便之前的正则化方法也可能失效。

> **注：数据稀缺是过拟合最常见的原因。**

数据增强适用于只能访问少量记录的场景。在数据增强中，我们通过加入新的副本人为地增加训练数据。这些新副本是从训练数据集中抽取的原始样本的软修改或硬修改克隆。

为了模拟过拟合场景，在本实验中我们仅使用 MNIST 数据集的一个小子集。实验内容包括使用数据增强来训练模型并检查结果。

### MNIST 中的数据增强

对于图像数据集，我们有一组广泛的变换可用于数据增强，例如：平移、旋转、色彩空间变换、模糊、翻转、裁剪、拉伸、改变亮度、锐化，等等。

MNIST 是一个图像数据集，由手写数字的 28x28 微小灰度像素图像组成。在本实验中，我们通过对源图像施加小幅旋转来生成增强副本。请看以下部分示例：

![](images/Figure_11.18.png)

**图 11.18：对 MNIST 施加随机旋转**

我们可以使用 OpenCV 旋转 MNIST 中的图像：

```
Tensor_1D rotate(Tensor_1D &instance, float angle) {

auto data = instance.data();
cv::Mat1f src(28, 28, data);
cv::Mat1f rotated;

cv::Mat rotation_mat = cv::getRotationMatrix2D(cv::Point2f(src.cols / 2, src.rows / 2), angle, 1.0);
cv::warpAffine(src, rotated, rotation_mat, cv::Size(src.cols, src.rows));

float * float_data = (float*) rotated.data;

Tensor_1D result = Eigen::TensorMap<Tensor_1D>(float_data, instance.dimension(0));

return result;
}
```

> **注：旋转图像及其他有用的变换将在第 14 章"计算机视觉模型入门"中更详细地介绍。**

我们可以使用以下函数生成包含旋转增强样本的数据集：

```
std::tuple<Tensor_2D, Tensor_2D>
augment_dataset(Tensor_2D &src_images, Tensor_2D &src_labels, int number_augmented_instances) {

const int N = src_images.dimension(0);
const int M = N + number_augmented_instances;

Tensor_2D result_images(M, src_images.dimension(1));
Tensor_2D result_labels(M, src_labels.dimension(1));

DimArray<2> zero_offset = {0, 0};
DimArray<2> images_src_extents = {N, src_images.dimension(1)};
DimArray<2> labels_src_extents = {N, src_labels.dimension(1)};

// copying the original data
result_images.slice(zero_offset, images_src_extents) = src_images;
result_labels.slice(zero_offset, labels_src_extents) = src_labels;

// adding the augmented instances
std::uniform_int_distribution<> index_picker(0, N);
std::uniform_real_distribution<float> angle_picker(-30, 30);

for (int i = N; i < M; ++i) {
int src_index = index_picker(rd);
Eigen::Tensor<float, 1> instance = src_images.chip<0>(src_index);
Eigen::Tensor<float, 1> label = src_labels.chip<0>(src_index);

float angle = angle_picker(rd);
result_images.chip<0>(i) = rotate(instance, angle);
result_labels.chip<0>(i) = label;
}

auto result = std::make_tuple(result_images, result_labels);
return result;
}

int main(int, char **)
{
// original images
auto [training_images_original, training_labels_original, validation_images, validation_labels] = load_data(100, 2000);

// dataset containing original data + augmented instances
auto [training_images, training_labels] = augment_dataset(training_images_original, training_labels_original, 100);
...
}
```

在这段代码中，每个新副本都被有放回地采样，然后旋转一个 [-30°, 30°] 范围内的随机角度。

使用增强数据训练模型得到如下性能：

![](images/Figure_11.19.png)

**图 11.19：使用增强数据训练**

在本实验中，我们实际上是在使用增强样本来增加训练样本的数量。注意，增强样本是在运行时创建的。这种方法被称为在线数据增强（online data augmentation）。在离线数据增强中，增强样本被生成后保存到磁盘以供进一步使用。两种方法的优缺点以及数据增强中的其他重要方面将在本书后面介绍。

## DropOut

DropOut [7] 是最成功的、用于正则化深度学习模型的拓扑方法，其基于断开一个或多个模型单元的思想。

简而言之，在训练期间，一个或多个神经元（单元）会在短时间内（如单轮次）从网络中断开。被断开的神经元使用二项分布进行采样。在 dropout 中，断开一个神经元的概率是一个数 *p*，满足 0 < *p* < 1。因此，每个神经元不被断开的概率为 1 – *p*。数 1 – *p* 被称为保留概率（keep probability）。在每一步中，被断开的神经元会再次连接，可在下一次运行中再次被断开或保留。

这种机制能降低过拟合的原因有很多。最被广泛接受的是，dropout 向训练中注入了噪声，降低了模型记忆训练数据集的概率。

### 实现 DropOut

在实现方面，dropout 有两个工作场景：训练和预测。

在训练期间，我们并非真正断开一个单元。相反，我们生成一个由零和一组成的掩码 *M*，其中零表示断开的单元，一表示连接的神经元。该掩码在前向和反向步骤中都会使用。我们可以将其表述如下：

![eq](images/eq123.jpg)

其中，

![eq](images/eq133.jpg)

因此，每个单元 *i* 有概率 *p* 被断开，(1 - p) 被保留。*p* 的值不必每一层都相同。对于输出层，一般来说 *p = 0*，这意味着 dropout 机制不在输出层起作用。对于隐藏层，像其他任何超参数一样，*p* 必须通过实验确定。*p* 的常用值为 0.1、0.2、0.3、0.5 和 0.8。

模型训练完成后，便可以做出预测。当模型进行预测时，我们需要考虑训练阶段单元的丢弃。为了将其考虑在内，dropout 的原始论文建议将输出按 *(1 – p)* 的值进行缩放：

![eq](images/eq143.jpg)

不过，这并不是 dropout 最常见的实现方式。通常，人们使用一种称为反向 dropout（inverted dropout）[8] 的方法来实现 dropout。在反向 dropout 中，神经元输出仅在训练阶段被缩放：

![eq](images/eq157.jpg)

因此，在预测步骤中，不需要对网络做任何改动。也就是说，我们无需改变网络以考虑 *p* 或 *(1 – p)* 来做出预测。我们将在下节中使用这种反向 dropout 方式来说明 dropout。

## 实验 5：DropOut 示例

让我们如下实现一个 dropout 层：

```
template <typename Device, int _RANK, typename GEN>
class DropoutLayer : public Layer<Device, _RANK, _RANK>
{
public:
DropoutLayer(Device &device, TYPE drop_prob, GEN & gen) : Layer<Device, _RANK, _RANK>(device, "book.layers.dropout"), drop_prob(drop_prob), gen(gen) {}

virtual ~DropoutLayer() {}

virtual Tensor<_RANK> predict(const Tensor<_RANK> &input) const {
return input;
}

// forward() and backward() defined here...

private:
Eigen::Tensor<bool, _RANK> mask;
TYPE drop_prob;
GEN gen;
};
```

在 forward() 中，我们使用 dropout_mask() 设置一个掩码来计算层的输出：

```
virtual void forward(const Tensor<_RANK> &input) {

if (this->mask.size() != input.size()) {
this->mask = Eigen::Tensor<bool, _RANK>(input.dimensions());
}
if (this->output.size() != input.size()) {
this->output = Tensor<_RANK>(input.dimensions());
}
dropout_mask(this->gen, this->mask, this->drop_prob);
auto zero = this->output.constant(0);
TYPE keep = TYPE(1.) - this->drop_prob;
auto scale = this->output.constant(TYPE(1.) / keep);
this->output.device(this->device) = this->mask.select(input, zero) * scale;
}
```

注意，我们存储掩码以便在 backward() 中进一步使用。函数 dropout_mask() 定义如下：

```
template<typename Generator, int _RANK>
void dropout_mask(Generator& gen, Eigen::Tensor<bool, _RANK> &tensor, TYPE drop_prob)
{

std::uniform_real_distribution<TYPE> uniform_distro(0., 1.);
tensor = tensor.unaryExpr([&uniform_distro, &gen, &drop_prob](TYPE) {
TYPE val = uniform_distro(gen);
return val >= drop_prob;
});

}
```

这个函数使用均匀分布对掩码进行采样。

dropout 层没有内部可训练参数。因此，我们可以将 backward() 仅定义为将梯度反向传播到上一层：

```
virtual void backward(const Tensor<_RANK> &upstream, bool propagate) {
if (propagate) {
if (this->downstream.size() != this->mask.size()) {
this->downstream = Tensor<_RANK>(this->mask.dimensions());
}
auto zero = upstream.constant(0);
TYPE keep = TYPE(1.) - this->drop_prob;
auto scale = upstream.constant(TYPE(1.) / keep);
this->downstream.device(this->device) = this->mask.select(upstream, zero) * scale;
}
}
```

backward() 通过使用以下公式对上游进行缩放来设置下游梯度：

![eq](images/eq163.jpg)

这可以通过链式法则推导得出。一旦定义了 DropoutLayer，我们就可以用它来设置我们的模型：

```
template <typename Device>
class Model {

public:

Model(Device &device, const int hidden_layer_size) {

Tensor_2D W1(28*28, hidden_layer_size);
glorot_uniform_initializer(rng, W1);
this->dense_1 = new DenseLayer(device, W1, new ReLU<Device, 2>(device));

this->dropout_1 = new DropoutLayer<Device, 2, GEN>(device, 0.2, rng);

Tensor_2D W2(hidden_layer_size, 64);
glorot_uniform_initializer(rng, W2);
this->dense_2 = new DenseLayer(device, W2, new ReLU<Device, 2>(device));

this->dropout_2 = new DropoutLayer<Device, 2, GEN>(device, 0.5, rng);

Tensor_2D WC(64, 10);
glorot_uniform_initializer(rng, WC);
this->output_layer = new SoftmaxCrossEntropyLayer(device, WC);
}

//...

private:
DenseLayer<Device> *dense_1;
DropoutLayer<Device, 2, GEN> *dropout_1;
DenseLayer<Device> *dense_2;
DropoutLayer<Device, 2, GEN> *dropout_2;
SoftmaxCrossEntropyLayer<Device> *output_layer;
};
```

这个模型与之前实验中使用的模型之间的区别在于加入了两个 dropout 层：

```
DropoutLayer<Device, 2, GEN> *dropout_1;
DropoutLayer<Device, 2, GEN> *dropout_2;
```

它们按如下方式初始化：

```
this->dropout_1 = new DropoutLayer<Device, 2, GEN>(device, 0.2, rng);
this->dropout_2 = new DropoutLayer<Device, 2, GEN>(device, 0.5, rng);
```

注意，我们为每个层设置了不同的丢弃概率。我们可以将此模型表示如下：

![](images/Figure_11.20.png)

**图 11.20：使用 DropOut 的模型**

我们必须重新定义模型的 forward() 和 backward() 方法以将 dropout 层考虑在内：

```
void forward(const Tensor_2D &input) {
this->dense_1->forward(input);
this->dropout_1->forward(this->dense_1->get_output());
this->dense_2->forward(this->dropout_1->get_output());
this->dropout_2->forward(this->dense_2->get_output());
this->output_layer->forward(this->dropout_2->get_output());
}

void backward(const Tensor_2D &upstream) {
this->output_layer->backward(upstream, true);
this->dropout_2->backward(output_layer->get_downstream(), true);
this->dense_2->backward(dropout_2->get_downstream(), true);
this->dropout_1->backward(dense_2->get_downstream(), true);
this->dense_1->backward(this->dropout_1->get_downstream(), false);
}
```

由于我们使用反向 dropout 实现 dropout，predict() 中不需要做任何改动：

```
Tensor_2D predict(const Tensor_2D &input) {
auto y0 = this->dense_1->predict(input);
auto y1 = this->dense_2->predict(y0);
auto result = this->output_layer->predict(y1);
return std::move(result);
}
```

由于 dropout 层没有可训练参数，我们在更新步骤中无需调用它们：

```
void update(const float learning_rate, int epoch) {
this->dense_1->update(learning_rate, epoch);
this->dense_2->update(learning_rate, epoch);
this->output_layer->update(learning_rate, epoch);
}
```

这些修改的结果如下：

![](images/Figure_11.21.png)

**图 11.21：使用 dropout 的训练与验证损失**

加入 dropout 层后，模型对过拟合取得了更好的响应。我们可以注意到，dropout 给训练引入了噪声行为。这也可以在准确率中观察到：

![](images/Figure_11.22.png)

**图 11.22：使用 dropout 的训练与验证准确率**

在真实世界的深度学习项目中，dropout 经常用于正则化使用杂乱数据集的模型训练。我们显然可以将 dropout 与本章讨论的其他正则化技术结合使用。事实上，在开发真实模型时，我们经常组合不止一种正则化方法，旨在获得一个最终不过拟合的模型。

## 本章小结

在本章中，我们通过不同的实际实验学习了一些最重要的正则化技术，例如 L1 和 L2 正则化、早停、数据增强和 dropout。我们还了解到模型规模是模型容量和泛化性能的一个关键因素。

然而，这里最重要的一点是正确使用验证数据集评估模型性能的重要性。我们讨论了仅对训练数据评估模型性能是一个巨大的方法性错误。

优化与正则化是机器学习中的两个核心关注点。在下一章中，我们将讨论训练流水线以及模型评价指标的实现，以提供更多对我们模型的控制。

## 练习

1. 复现多项式拟合实验。增加训练样本的数量，并重新评估每个多项式模型的性能。解释你的发现。

2. 再次考虑仅使用一小部分训练样本训练 MNIST 的示例。如果训练数据集不平衡会怎样？例如，如果 50% 的训练数据仅由某一个特定标签组成，我们可以预期会出现什么问题？

3. 重复实验 2 中的模型训练。这一次，使用完整数据集（60k）进行训练，并使用 1 万验证样本来验证模型。如果我们使用整个数据集，可以做些什么使模型过拟合？

## 参考文献

[1] Bishop, Pattern Recognition and Machine Learning, Springer, 2006.

[2] Goodfellow, Bengio and Courville, Deep Learning, MIT Press, 2016.

[3] Linear algebra and decompositions, **https://eigen.tuxfamily.org/dox/group__TutorialLinearAlgebra.html**

[4] Yann LeCun, MNIST handwritten digit database, **https://yann.lecun.com/exdb/mnist/**

[5] James D. McCaffrey, L2 Regularization and Back-Propagation, **https://jamesmccaffrey.wordpress.com/2017/02/19/l2-regularization-and-back-propagation/**

[6] James D. McCaffrey, Implementing Neural Network L1 Regularization, **https://jamesmccaffrey.wordpress.com/2017/06/27/implementing-neural-network-l1-regularization/**

[7] Nitish Srivastava et al, Dropout: A Simple Way to Prevent Neural Networks from Overfitting, **https://www.cs.toronto.edu/~rsalakhu/papers/srivastava14a.pdf**

[8] James D. McCaffrey, Neural Network Dropout and Inverted Dropout, **https://jamesmccaffrey.wordpress.com/2019/05/07/neural-network-dropout-and-inverted-dropout/**

加入本书的 Discord 空间

加入本书的 Discord 工作区以获取最新更新、优惠、全球技术动态、新版本发布以及与作者的交流：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 12 章　实现交叉验证、小批量与模型性能指标

## 引言

在上一章中，我们介绍了 hold-out（留出法），这是一种用于检查训练过程是否使模型过拟合的技术。尽管通常很有用，但留出法会消耗宝贵的、无法用于训练模型的数据。在数据稀缺的场景下，这个问题可能十分严重。为应对此类场景，我们引入另一种名为交叉验证的验证技术。我们还会介绍深度学习项目中最常用的性能指标，重点关注它们在各种情形下的适用性。最后，本章讨论一种名为小批量的关键训练方案，并以随机梯度下降作为用例。

## 本章结构

本章路线图如下：

- 本章实验
- 评估模型性能
- 常用性能评估指标
- 实验 1：实现混淆矩阵及派生指标
- 其他类型的指标
- 理解交叉验证
- 实验 2：实现分层 k 折交叉验证
- 使用小批量训练
- 实验 3：使用小批量训练模型
- 实验 4：实现随机梯度下降

## 学习目标

读完本章后，你将知道如何针对每种情形选用合适的指标，可靠地评估模型性能。你还将了解不同的训练方案，以便更好地与手头的任务和数据相结合。最后，你将知道如何使用小批量来训练模型——这是一种必不可少的训练方案，能让你充分利用大部分计算资源获得更好的预测结果。

## 本章实验

本章包含四个实验：

| ID（编号） | Description（描述） |
|---|---|
| Exp-12.1 | 实现混淆矩阵及派生指标 |
| Exp-12.2 | 实现分层 k 折交叉验证 |
| Exp-12.3 | 使用小批量训练模型 |
| Exp-12.4 | 实现随机梯度下降 |

表 12.1：本章实验列表

## 评估模型性能

模型评价指标是一个函数，给定模型和数据集，输出一个或多个数值。初看之下，指标与代价函数非常相似。事实上，代价函数在给定模型和数据集时也会提供一个数值。然而，与代价函数不同，指标不一定需要可微。

最直观的指标例子是成功率，通常称为准确率：

![eq](images/eq116.jpg)

假设我们使用验证数据集评估模型的准确率，发现预测正确的比例为 90%。正如上一章所讨论，这个验证性能是对模型在未来数据上真实性能的泛化估计。这一估计与真实成功率之间的接近程度，取决于我们验证集的质量与规模。

假设每个预测都是一个独立事件，我们可以将分类器的输出视为一个伯努利过程，并为所达到的性能评估一个置信区间 [1]。这一过程为真实成功率提供了一个置信范围。例如，在 80% 置信度、100 个验证样本下，真实成功率落在区间 [84.4% – 95.6%] 中的某处。如果验证数据集更大，例如 1000 个样本，我们可以得到更窄的置信区间 [88.2% – 91.8%]。置信区间越小越好。

说输出服从伯努利过程，意味着预测服从二项分布。我们可以用它来考虑一些情形。例如，估计成功率 *p = 90%*，并使用二项式公式 [2]：

![eq](images/eq214.jpg)

我们可以发现，该分类器在 20 次预测中至少误分类 3 个样本的概率为 32.3%，考虑到 90% 的成功率，这是一个高得惊人的失败概率。

> **注：** 关于使用二项分布来表示模型输出的详细讨论超出了本书的范围。

尽管是一项重要指标，但仅以成功率来评估模型性能并不总是被推荐。这个问题将在下一节解释。

### 仅用准确率选择模型的缺陷

初看之下，面对两个模型，选择准确率更高的那个似乎合理。然而，这并不总成立。由于一个常见的数据问题——类别不平衡 [3]，仅考虑准确率来选择模型是非常危险的。事实证明，某些数据集的类别比例极其倾斜，也就是说，某一类的样本数量与另一类的样本数量差异巨大。

例如，考虑一个有 1000 条记录的数据集，其中只有 50 条样本被标记为 A 类，950 条样本被标记为 B 类。一个总是预测为 B 类的劣质分类器在该数据集上能达到 95% 的准确率。尽管准确率很高，这个分类器完全无用，对 A 类的记录严重欠拟合。参见下图：

![](images/Figure_12.1.png)

**图 12.1：一个严重不平衡的数据集**

不平衡数据集在真实项目中非常常见。欺诈数据通常是这类数据问题的经典例子。涉及离群点检测或罕见自然现象的任务，常常产生只有少数记录代表一个或多个类别的数据集。在这类数据集上仅使用准确率，最终会给一个实际上很差的模型给出虚高的性能。

像这样的情况下，更推荐使用混淆矩阵（以及由它派生的指标）。

## 常用性能评估指标

按类别统计成功与失败的次数，能够让我们掌握模型在给定数据集上的真实表现，无论其是否平衡。这正是混淆矩阵 [1] 背后的思想，本节将对此进行说明。

### 混淆矩阵

考虑一个二分类器，它为每一条输入样本 X 分配标签 A 或 B。如果我们知道 X 的真实标签 T，在预测 X 之后，只有四种可能：

- T 是 A，且分类器正确预测为 A。这称为 TRUE POSITIVE（真正例，TP）
- T 不是 A，且分类器正确地没有预测为 A。这称为 TRUE NEGATIVE（真负例，TN）
- T 不是 A，但分类器误预测为 A。这称为 FALSE POSITIVE（假正例，FP）
- T 是 A，但分类器误没有预测为 A。这称为 FALSE NEGATIVE（假负例，FN）

给定数据集，我们可以将 TP 计算为所有真正例预测的数量，TN 为所有真负例预测的数量，FP 为所有假正例的数量，FN 为所有假负例的数量。最后，我们可以将 TP、TN、FP 和 FN 排成如下表格：

![](images/Figure_12.2.png)

**图 12.2：混淆矩阵布局**

上面这张表称为混淆矩阵。混淆矩阵提供了表示分类器性能的重要指示量：精确率、召回率、准确率、真负例率、F1 分数以及许多其他指标。

### 精确率与召回率

精确率定义如下：

![eq](images/eq314.jpg)

精确率是一个 0–100% 的指示量，表示在所有正类预测中，被正确识别的真正例所占的比例。在最坏情形下，TP 和精确率均为零。在另一端，不存在假正例预测，FP 为零，精确率为 100%。

精确率不把假负例计入。因此，一个假负例预测数量很高的糟糕系统，仍然可能获得不错的精确率。正因如此，我们在评估模型时也会考虑召回率：

![eq](images/eq412.jpg)

注意，假负例是未被正确预测的正类样本。因此，召回率表示在所有正类样本中，真正例预测所占的比例。

### 准确率

成功率，也就是准确率，可以通过混淆矩阵对角线之和除以总和得到：

![eq](images/eq512.jpg)

准确率有其局限性，如前一节所述。然而，与精确率和召回率结合使用时，它能提供关于模型性能的重要指示。

### F1 分数

使用多个指标来比较不同模型的性能是困难的。如果一个模型精确率更高但召回率很差，我们该怎么办？考虑到这一点，我们使用诸如 F1 分数这样的组合指标，它同时利用精确率和召回率计算：

![eq](images/eq614.jpg)

将 F1 分数绘制出来，我们得到一个平滑曲面：

![](images/Figure_12.3.png)

**图 12.3：F1 分数曲面**

不存在鞍点区域和剧烈变化，这表明 F1 分数很适合作为自动超参数优化的目标。在超参数优化中，算法生成不同的超参数组合，并通过适应度函数比较它们的性能来选择最佳组合。一种流行的做法是使用遗传算法来生成候选解，并以 F1 分数作为适应度函数。

遗传算法 [4] 是机器学习中另一类受生物启发的算法，通常用于优化问题。详细介绍它们超出了本书的范围。

> **注：** 读者可以参阅《Learning Genetic Algorithms with Python》（Ivan Gridin，BPB，2021）一书，进一步了解如何使用遗传算法解决问题。

## 实验 1：实现混淆矩阵及派生指标

为二分类问题实现混淆矩阵可能很简单。然而，为多分类问题计算这些矩阵可能会带来一些性能挑战。在本实验中，我们将使用 Eigen 实现混淆矩阵及其派生指标。

### 多分类任务

除了二分类问题，混淆矩阵也可应用于多分类任务。在多分类任务中，类别多于两个，且每个样本只被分配到一个标签。多分类数据集的一个好例子是 MNIST，其中有十个类别，每张图像只被分配到其中一个。

在常规情形下，真实标注数据和预测结果由两张包含独热编码数组的列表组成。考虑以下示例，其中 TRUE 表示真实标注标签数据，PRED 表示某个未知分类器的输出预测：

```
int main(int, char **)
{

Eigen::Tensor<float, 2> TRUE(20, 3);
TRUE.setValues({{0, 1, 0}, {1, 0, 0}, {0, 0, 1}, {0, 1, 0}, {0, 1, 0},
{0, 1, 0}, {1, 0, 0}, {0, 1, 0}, {0, 1, 0}, {1, 0, 0},
{0, 1, 0}, {0, 1, 0}, {1, 0, 0}, {0, 0, 1}, {0, 0, 1},
{0, 1, 0}, {1, 0, 0}, {0, 1, 0}, {1, 0, 0}, {0, 0, 1}});

Eigen::Tensor<float, 2> PRED(20, 3);
PRED.setValues({{1, 0, 0}, {1, 0, 0}, {0, 0, 1}, {1, 0, 0}, {0, 1, 0},
{0, 0, 1}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {1, 0, 0},
{0, 1, 0}, {1, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1},
{0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 0}});

auto confusion_matrix = calc_confusion_matrix(TRUE, PRED);

std::cout << confusion_matrix << "\n";

return 0;
}
```

如果分类器完美预测了数据，PRED 就等于 TRUE。然而，一些误预测会导致两个数组之间的差异。混淆矩阵提供了一种简便的方法来度量这些差异。

使用 Eigen，我们可以通过以下函数计算这个混淆矩阵：

```
Eigen::Tensor<int, 2> calc_confusion_matrix(const Tensor_2D &TRUE, const Tensor_2D &PRED)
{
if (TRUE.dimension(0) != PRED.dimension(0) || TRUE.dimension(1) != PRED.dimension(1))
{
throw std::invalid_argument("The dimensions of parameters do not match");
}
if (TRUE.dimension(1) < 2)
{
throw std::invalid_argument("The number of classes need to be greater or equals to 2");
}

const int num_registers = TRUE.dimension(0);
const int num_classes = TRUE.dimension(1);
Eigen::Tensor<int, 2> result(num_classes, num_classes);
result.setZero();

const Eigen::array<Eigen::IndexPair<int>, 1> contract_dims = {Eigen::IndexPair<int>(1, 0)};
DimArray<1> max_dim({1});
DimArray<1> sum_dim({0});
DimArray<2> bcast_dim = {1, num_classes};
const Eigen::array<int, 2> reshape_dim = {num_registers, 1};

auto PRED_one_hot = book::utils::one_hot<TYPE>(PRED);

for (size_t clazz = 0; clazz < num_classes; ++clazz)
{

Tensor_2D mold(num_classes, num_classes);
mold.setZero();
mold(clazz, clazz) = 1;

auto matches = TRUE.contract(mold, contract_dims).maximum(max_dim).reshape(reshape_dim).broadcast(bcast_dim);

auto prod = (PRED_one_hot * matches).cast<int>();
auto conters = prod.sum(sum_dim);

result.chip<0>(clazz) = conters;
}

return result;
}
```

下面这一行：

```
auto mask = TRUE.contract(mold, contract_dims).maximum(max_dim).reshape(reshape_dim).broadcast(bcast_dim);
```

会生成一个如下所示的掩码：

![](images/Figure_12.4.png)

**图 12.4：用于计算混淆矩阵的掩码**

在这个掩码中，class-0 样本所在列被填充为 1，其余列全为 0。接下来的两行使用这个掩码来查找 class-0 的计数器（*图 12.5*）：

```
auto prod = PRED * mask;
auto conters = prod.sum(sum_dim).cast<int>();
```

![](images/Figure_12.5.png)

**图 12.5：计算 class-0 的计数器**

程序对 class-1 和 class-2 重复这些步骤，然后输出得到的混淆矩阵：

![](images/Figure_12.6.png)

**图 12.6：我们的程序得到的混淆矩阵**

让我们把这些值放入一个便于查看的布局中：

![](images/Figure_12.7.png)

**图 12.7：一个 3 类别数据集的混淆矩阵示例**

利用上图，很容易弄清楚一些计数器。对角线上的值是正确的预测，即分类器正确预测了 3 个 class-0 样本、6 个 class-1 样本，以及仅 2 个 class-2 样本。

对角线下方的值称为假负例，表示误分类。该矩阵显示，有 3 个被分类为 class-0 的样本实际上是 class-1；有 1 个样本被分类为 class-1，但实际上它是 class-2。

对角线上方的值同样是错误分类的计数器，它们表示假正例。例如，有 2 个样本被分类为 class-1，尽管它们实际上是 class-0 样本。

一旦我们得到混淆矩阵，就可以评估派生指标，如精确率、召回率、准确率和 F1 分数，如下所示：

```
float precision(const size_t class_index, const Eigen::Tensor<int, 2> & confusion_matrix) {
auto column = confusion_matrix.chip<1>(class_index);
float total = ((Eigen::Tensor<int, 0>)(column.sum()))(0);
float tp = confusion_matrix(class_index, class_index);
float result = tp / total;
return result;
}

float recall(const size_t class_index, const Eigen::Tensor<int, 2> & confusion_matrix) {
auto row = confusion_matrix.chip<0>(class_index);
float total = ((Eigen::Tensor<int, 0>)(row.sum()))(0);
float tp = confusion_matrix(class_index, class_index);
float result = tp / total;
return result;
}

float accuracy(const Eigen::Tensor<int, 2> & confusion_matrix) {
Eigen::Tensor<int, 0> trace = confusion_matrix.trace();
float diagonal = trace(0);
float total = ((Eigen::Tensor<int, 0>)(confusion_matrix.sum()))(0);
float result = diagonal / total;
return result;
}

float f1_score(const size_t class_index, const Eigen::Tensor<int, 2> & confusion_matrix) {
float _precision = precision(class_index, confusion_matrix);
float _recall = recall(class_index, confusion_matrix);
float result = 2*_precision*_recall/ (_precision + _recall);
return result;
}
```

现在，我们可以像下面这样调用这些函数：

```
std::cout << "\nprecision class 0: « << precision(0, confusion_matrix) << "\n";
std::cout << "precision class 1: " << precision(1, confusion_matrix) << "\n";
std::cout << "precision class 2: " << precision(2, confusion_matrix) << "\n\n";

std::cout << "recall class 0: " << recall(0, confusion_matrix) << "\n";
std::cout << "recall class 1: " << recall(1, confusion_matrix) << "\n";
std::cout << "recall class 2: " << recall(2, confusion_matrix) << "\n\n";

std::cout << "f1_score class 0: " << f1_score(0, confusion_matrix) << "\n";
std::cout << "f1_score class 1: " << f1_score(1, confusion_matrix) << "\n";
std::cout << "f1_score class 2: " << f1_score(2, confusion_matrix) << "\n\n";

std::cout << "accuracy: " << accuracy(confusion_matrix) << "\n";
```

程序最终生成如下输出：

![](images/Figure_12.8.png)

**图 12.8：从混淆矩阵获取派生指标**

### Hard-max 与独热编码

在前面的示例中，PRED 张量由 0 和 1 组成：

```
Tensor_2D PRED(20, 3);
PRED.setValues({{1, 0, 0}, {1, 0, 0}, {0, 0, 1}, {1, 0, 0}, 
{0, 1, 0}, {0, 0, 1}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {1, 0, 0},
{0, 1, 0}, {1, 0, 0}, {1, 0, 0}, {0, 1, 0}, 
{0, 0, 1}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 0}});
```

在实际中，PRED 通常填充的是得分，例如来自 softmax 输出层的 logits：

```
PRED.setValues({{0.44, 0.37, 0.18}, {0.61, 0.29, 0.09}, 
{0.01, 0.06, 0.92}, {0.67, 0.19, 0.13154},
{0.11, 0.83, 0.05}, {0.2, 0.30, 0.48}, {0.04, 0.60, 0.34}, 
{0.19, 0.77, 0.027},
{0.43, 0.54, 0.02}, {0.61, 0.12, 0.25},
 {0.45, 0.47, 0.06}, {0.99, 0.0, 0.01},
{0.47, 0.44, 0.07}, {0.11, 0.75, 0.13}, 
{0.09, 0.28, 0.62}, {0.31, 0.36, 0.32},
{0.39, 0.56, 0.04}, {0.22, 0.53, 0.24}, 
{0.13, 0.08, 0.77}, {0.92, 0.08, 0.0}});
```

对于这样的情况，有一个流行的操作叫做 hard-max。基本上，hard-max 使用独热编码来转换所提供的张量：

`one_hot({``0.44``, ``0.37``, ``0.18``}) = {``1``, ``0``, ``0``}`

一旦 PRED 被独热编码，我们就可以像前面描述的那样计算混淆矩阵。

## 其他类型的指标

除了那些由混淆矩阵派生的指标之外，我们还可以使用许多其他指标，本节将对此进行讨论。

### 将代价函数用作性能指标

代价函数是为在参数空间中驱动训练搜索而设计的函数。然而，使用代价函数来度量模型性能并没有问题。

此外，使用一种类型的代价函数训练模型、却使用另一种代价函数评估模型性能，也完全没有问题。事实上，结合不同的代价函数来训练和评估模型是相当常见的做法。

为什么要使用不同的代价函数作为指标？一般来说，指标旨在提供人类可读的结果。极少情况下，用于训练模型的最佳代价函数同时也是最容易被人类理解的函数。这就是为什么我们经常使用 `mse()` 或 `rmse()` 作为性能评估指标，即使实际拟合模型的代价函数是另一个函数。

### 任务专用指标

某些任务更适合用专用指标来评估。任务专用指标仅对某个特定的、定义明确的任务有用。一个好例子是 BLEU（Bilingual Evaluation Understudy，双语评估替补），一个用于评估机器翻译文本质量的指标。当然，用任务专用指标去评估另一个不同任务的性能可能是无用的。

在后续章节中，我们将学习如何使用一个专用指标来衡量目标定位系统的质量，它叫做 IoU（Intersection over Union，交并比）。参见下图：

![](images/Figure_12.9.png)

**图 12.9：用于目标定位系统的 IoU 指标**

我们将在 *第 17 章《开发目标定位系统》* 中详细讲解 IoU 指标。

## 理解交叉验证

数据很丰富，但高质量、有标注的数据通常很稀缺。设想你正在开发一个模型，用于预测某种罕见的天体物理现象。所有可用的数据是人类文明两千多年来做出的几十次观测。不用说，你无法在短时间内获取新的真实数据来扩充数据集。

如果你打算使用留出法来验证模型，那就别无选择，只能保留相当大一部分记录（20% 或 30%）来检验模型是否过拟合。如你所知，这些数据不能用于训练模型。现在，你陷入了一种权衡：如果使用少量记录来训练，你很可能会得到一个过拟合的模型；另一方面，如果使用全部数据集来训练，你又无法检查模型是否过拟合。

解决办法是使用留出法之外的其他替代方案。事实上，针对这类场景我们可以使用不同的验证方案，例如本节介绍的交叉验证方案。

### 分层

无论你拥有小规模还是超大规模的数据，分层 [1] 总是值得的。再次考虑数据集被划分为 950 个 B 类样本和 50 个 A 类样本的情形。现在，设想我们将使用一种常规的留出训练方案，其中 20% 的样本被分配到验证集，其余数据被分配到训练数据。再设想，出于随机化的缘故，全部 50 个 A 类样本都落入了验证集。如果训练数据集中连一个 A 类记录都没有，很难想象模型能够学会如何识别 A 类样本。

在分层中，训练集和验证集拥有每个类别的相同比例。因此，在 1000 条记录中有 50 条为 A 类的情形下，大约会有 10 条被纳入验证集，剩下的 40 条被纳入训练集。于是，使用分层为每一类别在训练集和验证集中都得到相似的代表性提供了某种保证。

### k 折交叉验证

尽管有用，分层只是解决类别表示不均问题的一部分。在 k 折交叉验证中，全部数据都被用于训练，也全部数据都被用于验证模型。

顾名思义，在 k 折交叉验证中，数据被划分为大约相等的 k 个子集，称为折（fold）。然后，我们训练模型 k 次。在每一轮训练中，其中一折用于验证，其余折用于训练模型。这一方案如下图所示：

![](images/Figure_12.10.png)

**图 12.10：5 折交叉验证示例**

上面的示例将数据划分为五折。因此，我们将训练模型五次，或者说五轮。在每一轮中，四折组合成一个训练数据集，一折仅用于验证。最终，我们得到五组指标，将它们取平均即可得到整体模型性能。

k 的常用取值为 5、10 和 20。这种方法的优点在于每一折都在不同的轮次中既用于训练又用于验证。缺点是为了训练模型需要运行 k 次，这可能非常耗时。由于交叉验证被推荐用于数据较少的场景，这个缺点实际上算不上问题。

当然，使用分层 k 折交叉验证来训练模型是有意义的。在分层 k 折交叉验证中，每一折对每个类别都大致拥有相同比例的样本。下一节的示例正是这样实现的。

## 实验 2：实现分层 k 折交叉验证

将数据划分为 k 个子集并不是什么难事。然而，要保证每个子集都大致拥有每个类别的相同比例，则会带来一些挑战。实现分层的规范方法是使用被称为堆（heap）的、面向优先级的树形数据结构。更确切地说，本节示例使用了最小堆和哈希表 [5]，使最终时间开销为 O(N log(K))，其中 N 为样本数量，K 为折数。

最小堆 [6] 是一种树，其中每个节点的键值都大于或等于其父节点的键值。请看下面的最小堆表示：

![](images/Figure_12.11.png)

**图 12.11：最小堆示例**

在我们的算法中，每个节点的键是一个折，并且我们为每个类别都使用这样一个堆。位于顶部的节点持有该类别中样本数量最少的折。

请查看我们分层算法的伪代码：

stratify(registers, K, M):

begin

// K 为折的数量

// M 为类别数量

// 初始化 K 个折

folds: vector(K)

// 为 M 个类别各初始化一个最小堆

heaps: map

for each clazz in M:

heaps[clazz] = min-heap(clazz)

// 遍历每个样本，将其分配到正确的折

for each instance in registers:

clazz = find_instance_clazz(instance)

min-heap = heaps[clazz]

fold = min-heap.top()

fold.add_instance(instance)

min-heap.update_order()

return folds

end

该算法相关的计算时间开销在于这个循环：

for each instance in registers:

//...

事实上，我们在这里无法做得比 *O(N)* 时间更好。循环内几乎所有操作的时间开销都是 *O(1)*。唯一的例外是 `update_order()`，它的开销为 *O(log(K))*。因此，总体时间开销为 *O(N log(K))*。显著的空间开销由折内的数据构成，计为 *O(N)* 内存，加上存储折本身所需的 *O(K)*，以及存储 M 个大小为 K 的最小堆所需的 *O(M K)*。注意，一般而言 K 和 N 都是较小的值。

### 编码实现分层算法

在建立算法模型之后，让我们开始定义一个 `Fold` 类：

![](images/Figure_12.12.png)

**图 12.12：我们的 Fold 类的 UML 表示**

使用统一建模语言（UML）[7] 图的好处在于，能够轻松地传达软件组件更重要的方面。就 `Fold` 类而言，我们可以看到每个折对象都存储了相应的数据，以及一个无序映射来表示每个类别的相应计数器。这个映射有助于避免在我们每次需要选择一个折时重新扫描全部数据。

> **注：** 我们在这里使用 **std::unordered_map**，因为计数器的顺序无关紧要。因此，无序映射比 **std::map** 更快，也更适用于此函数。

其他细节可以在下面的 `Fold` 实现中观察到：

```
class Fold {

public:
Fold(long int instance_size, long int num_classes, size_t capacity) : num_classes(num_classes), capacity(capacity), instance_count(0) {
this->data = Eigen::Tensor<float, 2>(capacity, instance_size);
this->data.setZero();
}

void add_instance(const Eigen::Tensor<float, 1> &instance) {
if (!this->is_full()) {
// storing the instance
data.chip<0>(instance_count) = instance;

// increment counters
auto label_index = find_class_index(instance, this->num_classes);
++this->counters[label_index];
++this->instance_count;
}
}

bool is_full() const {
return this->instance_count >= this->capacity;
}

const int get_count(int label) const {
int result = 0;
if (this->counters.find(label) != this->counters.end()) {
result = this->counters.at(label);
}
return result;
}

private:
long int capacity;
long int num_classes;
Eigen::Tensor<float, 2> data;
size_t instance_count;
std::unordered_map<int, int> counters;
};
```

我们可以将折存储在一个容器中：

```
std::vector<Fold> folds;
folds.reserve(num_folds);

for (size_t i = 0; i < num_folds; ++i) {
Fold fold(instance_size, num_classes, capacity);
folds.emplace_back(fold);
}
```

查看 `add_instance()` 方法时，你可能已经注意到了对 `find_class_index` 的调用：

```
Eigen::Index find_class_index(const Eigen::Tensor<float, 1> &instance, long int num_classes) {
long int instance_size = instance.size();
Eigen::array<Eigen::Index, 1> offset = {instance_size - num_classes};
Eigen::array<Eigen::Index, 1> extents = {num_classes};
auto label_vec = instance.slice(offset, extents);
Eigen::Tensor<Eigen::Index, 0> label_index = label_vec.argmax(0);
auto result = label_index(0);
return result;
}
```

这个函数使用 Tensor 的 `argmax()` 归约器来查找标签索引。

> **注：** **argmax()** 是一个未被文档化的 Eigen Tensor 归约器，用于在给定轴（在我们的应用中使用轴 0）上查找具有最大值的系数索引。注意 **argmax()** 与 **maximum()** 归约器不同，后者提供的是最大值本身。

现在，我们可以像下面这样定义最小堆：

```
#include <queue>
using min_heap = std::priority_queue<Fold *, std::vector<Fold *>, std::function<bool(Fold *, Fold *)>>;
```

在 C++ 中，我们使用 STL 类 `std::priority_queue` [8] 来实现最小堆。在最小堆中，值最小的对象总是可以通过 `top()` 方法获取。因此，我们可以在常数时间内快速找到样本数量最少的折。

我们可以像下面这样初始化这些堆，并将它们存储在一个映射中：

```
std::unordered_map<int, min_heap> heaps;

for (size_t I = 0; i < num_classes; ++i) {

auto compare = [i](const Fold *a, const Fold *b) {
int count_a = a->get_count(i);
int count_b = b->get_count(i);
bool result = count_a > count_b;
return result;
};

auto heap = min_heap(compare);
for (auto &fold : folds) {
heap.push(&fold);
}

heaps[i] = heap;
}
```

我们为每个类别准备一个堆。这样，我们就能找到包含特定标签数量最少的折。

最后，我们可以将每个样本插入到相应的 `Fold` 中：

```
size_t row = 0;
while (row < num_registers) {

auto instance = data.chip<0>(row);
auto label = find_class_index(instance, num_classes);
auto &heap = heaps.at(label);

Fold *fold = heap.top();
heap.pop();

if (!fold->is_full()) {
fold->add_instance(instance);
++row;
heap.push(fold);
}
}
```

在 C++ 中更新优先队列的常见习惯做法是先移除顶部元素（使用 `pop()`）再重新插入（使用 `push()`）。这会强制堆重新排序，使最小的元素移动到堆顶。

现在，我们可以打印每个折中标签的分布情况，以检查我们的算法是否真的有效：

```
int total_registers = 0;
for (size_t fold_index = 0; fold_index < num_folds; ++fold_index) {

Fold &fold = folds.at(fold_index);
std::cout << "Fold #" << fold_index << ":\nLabels:\t";
for (size_t clazz = 0; clazz < num_classes; ++clazz) {
std::cout << clazz << "\t";
}
std::cout << "\n#regs:\t";
for (size_t clazz = 0; clazz < num_classes; ++clazz) {
int count = fold.get_count(clazz);
total_registers += count;
std::cout << count << "\t";
}
std::cout << "\n\n";
}
```

让我们在实践中检验一下我们的算法。在下面的示例中，我们使用 MNIST 的一个仅含 200 条记录的小子集，将它们划分为五折：

```
auto data = load_mnist_chunck("../../data/mnist", 200, true, seed);
std::cout << "Data loaded!\n";
std::cout << "data dimensions: " << data.dimensions() << "\n";

const long int num_registers = data.dimension(0);
const long int instance_size = data.dimension(1);
const long int num_classes = 10;
const size_t num_folds = 5;
```

这个程序生成如下输出：

![](images/Figure_12.13.png)

**图 12.13：使用分层 5 折交叉验证**

在这个示例中，手写数字 3 只有 17 个样本。这 17 张图像被分配到 5 折中的方式如下：(4, 4, 3, 3, 3)。注意每个折都不超过 40 条记录。

> **注：** 要了解更多关于堆、最小堆、哈希表以及算法复杂度的内容，我们推荐《Advanced Data Structures and Algorithms》（Abirami and Priya，BPB，2023）一书。

数据越小，问题越大。当小规模数据集登场时，k 折交叉验证能提供良好的结果。当然，什么是"小规模数据集"的定义取决于用于训练的底层硬件以及要执行的目标任务。

> **注：** 作为经验法则，如果记录数量少于特征数量的 30 倍，那么就该考虑如何应对小规模数据集了。

交叉验证、数据增强以及上一章介绍的那些正则化技术，都是讨论小规模数据集项目时的重要内容。

一旦验证方案确定，我们就可以训练模型了。下一节介绍小批量（minibatch），这是一种通过将数据集划分为称为小批量的小块来训练模型的非常常见的方法。

## 使用小批量训练

让我们重温梯度下降的伪代码：

Gradient-Descent (W, X, T, η, C, EPOCHS):

BEGIN:

for each epoch in EPOCHS:

Y = forward(X)

∇W = backward(Y, T, C)

W = W - η ∇W

END

到目前为止，我们一直使用完整的训练数据集一次性地训练模型以获得 Y。换句话说，所有训练数据被一起用来计算代价和梯度。这种方法效果不错。然而，它并非适用于所有场景的最佳方案。这种方法不奏效的一个著名场景是：当我们有无法装入计算机内存的超大数据集时。对于这样的场景，我们可以使用一种叫做小批量的技术。

使用小批量的核心思想是将训练数据划分为称为批（或 小批量）的更小数据包。于是，在每一轮次中，计算每个批的代价，从而每个批产生一次权重更新。请查看下面修改后的梯度下降伪代码：

Minibatch-Gradient-Descent (W, X, T, η, C, EPOCHS, mini-batch-size):

BEGIN:

for each epoch in EPOCHS:

minibatches = divide-in-batches(X, T)

for each batch in minibatches:

Y = forward(batch.X)

∇W = backward(Y, batch.T, C)

W = W - η ∇W

END

结果是，对于每一轮次，算法执行 `size(X)/mini-batch-size` 次更新。小批量的大小并不总是能完美整除数据集的大小。在这种情况，有三种替代方案：

- 最后一个批小于 `mini-batch-size`
- 丢弃最后一个批。
- 用其他批中的数据填充最后一个批中缺失的记录。

为了减少任何意外的偏置，小批量是以无放回的方式随机采样的。这意味着，对每一轮次而言，每个小批量的顺序都不同。

小批量大小通常像其他超参数一样通过实验确定。为了缩短总体耗时，人们有时会依据底层硬件的向量化单元的倍数来设置批大小，例如 16、32、256、1024、2048 等。另一种常见做法是只聚焦于模型训练性能来设置小批量大小。事实上，小批量大小与算法收敛时间之间有着重要关系，如接下来的实验所示。

## 实验 3：使用小批量训练模型

本实验涵盖使用小批量训练模型。实验内容是用不同的小批量大小训练同一个模型，以期深入了解这一超参数如何影响训练性能。

第一步是定义模型。让我们实现一个简单的 3 层模型，如下所示：

```
template <typename Device>
class Model {

public:

Model(Device &device) {

Tensor_2D W1(28*28, 128);
glorot_uniform_initializer(rng, W1);
this->dense_1 = new DenseLayer(device, W1, new ReLU<Device, 2>(device));

Tensor_2D W2(128, 64);
glorot_uniform_initializer(rng, W2);
this->dense_2 = new DenseLayer(device, W2, new ReLU<Device, 2>(device));

Tensor_2D WC(64, 10);
glorot_uniform_initializer(rng, WC);
this->output_layer = new SoftmaxCrossEntropyLayer(device, WC);
}

//...

private:
DenseLayer<Device> *dense_1;
DenseLayer<Device> *dense_2;
SoftmaxCrossEntropyLayer<Device> *output_layer;
};
```

这个简单模型由两个使用 ReLU 的 dense 层（dense 层）加上一个作为输出层的 softmax 层组成。下图展示了这个网络：

![](images/Figure_12.14.png)

**图 12.14：本实验中使用的模型**

训练内容为：将来自 MNIST 数据集的 *28x28* 图像输入模型，并将网络输出与真实标注输出进行比较。

这个模型类中有三个重要方法需要在此讨论：

```
void forward(const Tensor_2D &input) {
this->dense_1->forward(input);
this->dense_2->forward(this->dense_1->get_output());
this->output_layer->forward(this->dense_2->get_output());
}

void backward(const Tensor_2D &upstream) {
this->output_layer->backward(upstream, true);
this->dense_2->backward(output_layer->get_downstream(), true);
this->dense_1->backward(this->dense_2->get_downstream(), false);
}

void update(const float learning_rate, int epoch) {
this->dense_1->update(learning_rate, epoch);
this->dense_2->update(learning_rate, epoch);
this->output_layer->update(learning_rate, epoch);
}
```

训练算法调用这三个方法，分别执行前向计算以获得网络输出、梯度的反向计算，最后更新模型。

正如 *第 10 章《编写反向传播算法》* 中所解释的，训练使用网络输出与真实标注之间的差异来计算梯度。这些梯度被用来更新层内的权重。这一过程在下面的代码中实现：

```
template <typename MODEL, typename GEN>
void training(MODEL &model, GEN rng, const Tensor_2D &training_images, const Tensor_2D &training_labels, const Tensor_2D &validation_images, const Tensor_2D &validation_labels, const int minibatch_size, bool verbose = false) {

CategoricalCrossEntropy cost_fn;

const int MAX_EPOCHS = 20;
const float learning_rate = 0.1f;

int epoch = 0;
while (epoch < MAX_EPOCHS) {

auto begin = high_resolution_clock::now();

Batches batches(rng, minibatch_size, &training_images, &training_labels);

Batch<2, 2> * batch = batches.next();

while (batch) {

model.forward(batch->X);
model.backward(batch->T);
model.update(learning_rate, epoch);

batch = batches.next();
}

auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);

auto training_pred = model.predict(training_images);
float training_loss = cost_fn.evaluate(training_labels, training_pred);
float training_acc = accuracy(training_labels, training_pred);

auto validation_pred = model.predict(validation_images);
float validation_acc = accuracy(validation_labels, validation_pred);
float validation_loss = cost_fn.evaluate(validation_labels, validation_pred);

if (verbose) {
std::cout
<< "epoch:\t" << epoch << "\t"
<< "took:\t" << duration.count() << " mills\t"
<< "\ttraining_loss:\t" << training_loss
<< "\ttraining_acc:\t" << training_acc
<< "\tvalidation_loss:\t" << validation_loss
<< "\tvalidation_acc:\t" << validation_acc
<< "\n";
}

epoch++;

}

}
```

这段代码的关键在于，数据集如何被切分为小批量来喂给训练：

```
Batches batches(rng, minibatch_size, &training_images, &training_labels);

Batch<2, 2> * batch = batches.next();

while (batch) {

model.forward(batch->X);
model.backward(batch->T);
model.update(learning_rate, epoch);

batch = batches.next();
}
```

因此，对于每一轮次，训练循环执行的步数由下式给出：

![eq](images/eq711.jpg)

我们可以像下面的程序那样调用模型训练：

```
int main(int, char **)
{

const auto [training_images, training_labels, validation_images, validation_labels] = load_mnist("data/mnist");
std::cout << "Data loaded!\n";
std::cout << "training_images: " << training_images.dimensions() << "\n";
std::cout << "training_labels: " << training_labels.dimensions() << "\n";
std::cout << "validation_images: " << validation_images.dimensions() << "\n";
std::cout << "validation_labels: " << validation_labels.dimensions() << "\n\n";

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice device(&tp, threads);

std::cout << std::setprecision(4);

Model model(device);
int minibatch_size = 500;
training(model, rng, training_images, training_labels, validation_images, validation_labels, minibatch_size, true);

return 0;
}
```

运行这个程序会产生类似如下的输出：

![](images/Figure_12.15.png)

**图 12.15：使用小批量大小 128 训练 MNIST**

> **注：** 由于权重初始化等随机因素，每次执行这个程序都会提供不同的结果。

在这个示例中，在一轮次中训练循环了 `60,000/500 = 120` 步，每步对应一个小批量。结果，训练在每一轮次中执行了 120 次权重更新。这（部分地）解释了为什么模型仅在第一轮次就达到了约 93% 的验证性能！

我们可以比较几种不同的小批量配置，以理解小批量的选择如何影响最终模型性能：

![](images/Figure_12.16.png)

**图 12.16：使用不同的小批量大小训练**

使用小批量带来的显著性能提升是显而易见的。一般而言，使用小批量是有益的，尽管存在一些缺点。让我们先列出其优点：

- 内存大小：一次性使用全部数据集来训练模型，需要把所有数据都放入内存。对某些数据集来说，这并不可行。例如，ImageNet 训练数据集有 138 GB 的图像。对普通机器而言，把全部数据加载到内存中是不现实的。通过使用小批量，每一步只需将整体数据的一小部分（即那个批）加载到内存中。
- 正则化：使用小批量会引入一种随机信号，降低了过拟合的可能性。换句话说，使用小批量训练模型使它们更不容易过拟合。
- 局部极小值：使用完整数据集训练常常导致模型卡在局部极小值中。模型无法摆脱这种常常是劣质解的状况。小批量的使用注入了噪声，使算法得以逃离那些次优的局部解。
- 快速收敛：由于在小批量训练中，模型在每一轮次都会被更新多次，与全批量模式（仅在轮次结束时执行一次更新）相比，收敛更快。

使用小批量也有其缺点。最众所周知的包括：

- 总体时间开销：取决于底层 IO 系统和多线程处理器单元，使用小批量训练往往会增加总体训练时间。由于一起处理的数据更少，能发挥的向量化作用更小，导致训练时间更长。将内存切分为小块以及批分配机制也会影响总时间开销。
- 更小的学习率：使用小批量需要使用更小的学习率。使用小批量带来的噪声使训练对大步长的变化更敏感。因此，使用大的学习率有时会导致模型无法收敛。所以，必须使用更小的学习率。

由于当前真实世界数据集规模庞大，加之上述好处，使用小批量训练是实际项目中的常规设置。

当然，我们可以考虑把 1 作为小批量大小。这种配置被称为随机梯度下降，将在下一节讲解。

## 实验 4：实现随机梯度下降

随机梯度下降 [9]（SGD）是指使用仅含一个样本的小批量来执行梯度下降的名称。以这种方式运行梯度下降会在训练中注入尽可能多的噪声，通常会在正则化和模型性能方面带来有益的影响。另一方面，每一步只运行单个样本无法最大程度地利用向量化，有时会导致执行缓慢。

尽管我们可以像上一节那样用代码运行大小为 1 的小批量，但由于生成大小为 1 的批会带来开销，这并不被推荐。相反，我们应该按如下方式调整代码：

```
template <typename MODEL>
void training(MODEL &model, const Eigen::Tensor<float, 2> &training_images, const Eigen::Tensor<float, 2> &training_labels,
const Eigen::Tensor<float, 2> &validation_images, const Eigen::Tensor<float, 2> &validation_labels, bool verbose = false) {

CategoricalCrossEntropy cost_fn;

const int MAX_EPOCHS = 20;
const float learning_rate = 0.01f;

const int input_size = training_images.dimension(1);
const int output_size = training_labels.dimension(1);
const int num_registers = training_labels.dimension(0);

Eigen::array<Eigen::Index, 2> x_extent = {1, input_size};
Eigen::array<Eigen::Index, 2> t_extent = {1, output_size};

int epoch = 0;
while (epoch < MAX_EPOCHS)
{

std::vector<int> indexes(num_registers);
std::iota(indexes.begin(), indexes.end(), 0);
std::shuffle(indexes.begin(), indexes.end(), rd);

auto begin = high_resolution_clock::now();
for (int index : indexes) {
Eigen::array<Eigen::Index, 2> offset = {index, 0};
const Eigen::Tensor<float, 2> X = training_images.slice(offset, x_extent);
const Eigen::Tensor<float, 2> T = training_labels.slice(offset, t_extent);

model.forward(X);
model.backward(T);
model.update(learning_rate, epoch);
}

auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);

auto training_pred = model.predict(training_images);
float training_acc = accuracy(training_labels, training_pred);
float training_loss = cost_fn.evaluate(training_labels, training_pred);

auto validation_pred = model.predict(validation_images);
float validation_acc = accuracy(validation_labels, validation_pred);
float validation_loss = cost_fn.evaluate(validation_labels, validation_pred);

if (verbose) {
std::cout
<< "epoch:\t" << epoch << "\t"
<< "took:\t" << duration.count() << " mills\t"
<< "\ttraining_loss:\t" << training_loss
<< "\ttraining_acc:\t" << training_acc
<< "\tvalidation_loss:\t" << validation_loss
<< "\tvalidation_acc:\t" << validation_acc
<< "\n";
}

epoch++;

}

}
```

这个程序生成如下输出：

![](images/Figure_12.17.png)

**图 12.17：使用 SGD 训练**

这个实现的关键点在于我们如何逐个从数据集中取出样本：

```
std::vector<int> indexes(num_registers);
std::iota(indexes.begin(), indexes.end(), 0);
std::shuffle(indexes.begin(), indexes.end(), rd);

auto begin = high_resolution_clock::now();
for (int index : indexes) {
Eigen::array<Eigen::Index, 2> offset = {index, 0};
const Eigen::Tensor<float, 2> X = training_images.slice(offset, x_extent);
const Eigen::Tensor<float, 2> T = training_labels.slice(offset, t_extent);

model.forward(X);
model.backward(T);
model.update(learning_rate, epoch);
}
```

对于每一轮次，我们都会打乱数据集。当然，出于性能要求，我们无法真正打乱数据集本身。相反，我们使用一个向量来存储索引，并用这些索引来访问每个样本。该索引向量在每一轮次中被打乱。

正如我们在定义 SGD 时所说，算法遍历每个样本。这一开销导致训练耗时更长，每一轮次达到了整整六秒左右。

### SGD 的术语

深度学习社区围绕 SGD 存在着一些术语滥用。例如，某些框架使用术语 SGD 来指代任何形式的梯度下降。

不过，以下术语更受推荐，也更为常用：

- 批量梯度下降（Batch gradient descent）：指一次性使用完整数据集来执行梯度下降。
- 随机梯度下降（Stochastic gradient descent）：当每一步使用单个样本执行 GD 时。
- 小批量梯度下降（Minibatch gradient descent）：当 GD 在每次迭代中使用数据集的非单位比例部分时。

后续章节中的实验和示例均使用小批量梯度下降。

## 本章小结

本章介绍了三个重要概念：交叉验证、模型性能指标以及小批量。我们学习了如何使用混淆矩阵及派生指标，即使在数据集不那么平衡时，也能可靠地理解模型性能。

我们还学习了如何通过分层 k 折交叉验证来使用小规模数据集训练模型。最后，本章讨论了使用小批量来充分挖掘模型和训练性能。SGD 模型被引入，并取得了本书迄今为止在 MNIST 上的最佳性能。

下一章将介绍优化器以及梯度下降算法的各种变体，它们进一步改善了算法的搜索，通常在收敛时间和模型性能方面提供更好的结果。

## 练习

1. 考虑下面这个称为真负例率（true negative rate）的指标：

![eq](images/eq812.jpg)

使用给定的预计算混淆矩阵，用 Eigen 实现这一指标。

2. 解释真负例率如何能够用来评估模型性能。

3. 使用 SGD 在 MNIST 数据集上训练一个模型。使用上一章介绍的一种或多种正则化技术，使最终验证准确率达到 98.5% 以上。

## 参考文献

[1] Witten, Frank, & Hall, Data Mining, Practical Machine Learning Tools and Techniques, 2011, Morgan Kaufmann.

[2] Paul Meyer, Introductory Probability and Statistical Applications, 1965, Addison-Wesley.

[3] Han, Kamber, & Pei, Data Mining, Concepts and Techniques, 2012, Morgan Kaufmann.

[4] Ivan Gridin, Learning Genetic Algorithms with Python, 2021, BPB.

[5] Abirami and Priya, Advanced Data Structures and Algorithms, 2023, BPB.

[6] Paul E. Black, "min-heap property", in Dictionary of Algorithms and Data Structures [online], Paul E. Black, ed. 17 December 2004. (accessed TODAY) Available from: **https://www.nist.gov/dads/HTML/minheapprop.html**

[7] Martin Fowler, UML Distilled, 2004, Addison-Wesley.

[8] std::priority_queue, available at **https://en.cppreference.com/w/cpp/container/priority_queue**

[9] Leon Bottou, Stochastic Gradient Learning in Neural Networks, 1991, available at **https://leon.bottou.org/publications/pdf/nimes-1991.pdf**


# 第 13 章　实现优化器

## 引言

本章讨论改进算法搜索的策略，具体而言是梯度下降算法三种最流行的变体：Momentum（动量）、RMSProp 和 Adam。我们将看到，这些通常被称为优化器（optimizer）的变体，能够提升梯度下降的性能，在收敛时间与质量方面达到当前最先进水平。

## 本章结构

本章内容路线图如下：

- 本章实验
- 优化最小化过程
- 引入动量
- 引入 RMSProp
- 引入 Adam
- 实验：比较优化器

## 学习目标

读完本章后，读者将了解如何实现梯度下降最重要的几种变体：Momentum、RMSProp 和 Adam。读者将理解这些算法的工作原理，以及如何应用它们来训练深度学习模型。

## 本章实验

本章只包含一个实验：

| ID（编号） | Description（描述） |
|---|---|
| Exp-13.1 | 比较优化器（Comparing optimizers） |

表 13.1：章节实验列表

## 优化最小化过程

考虑下面这个假想的二维代价曲面示意图：

![](images/Figure_13.1.png)

**图 13.1：绘制代价函数曲面 f(x,y)**

现在，考虑用等高线（level curves）[1] 来表示同一个曲面：

![](images/Figure_13.2.png)

**图 13.2：使用等高线层级表示代价曲面**

很多时候，由于代价曲面形状的特殊性，使用梯度下降训练模型会产生类似下面的行为：

![](images/Figure_13.3.png)

**图 13.3：梯度下降中权重更新的默认行为**

黑色箭头代表算法迭代过程中连续的权重更新。我们可以看到，它们通过在每一步交替更新方向，形成了一条锯齿状（zig-zag）路径。当然，这种锯齿状运动是 undesirable（不受欢迎）的，它最终会增加整体的收敛时间。我们能做得更好吗？是的，可以。

考虑在梯度下降中，权重 W 由梯度 ∇W 借助学习率 η 进行更新的常规方式：

![eq](images/eq117.jpg)

在本章中，我们将探索改变这条规则的三项技术。Momentum（动量）[2] 是这三项技术中的第一种。

Momentum 利用记忆的技巧来改变权重更新规则，如下所示 [3]：

![eq](images/eq215.jpg)

上述表达式展示了如何通过引入一个记忆元素 V（初始设为零）以及一个标量常数 β（满足 *0 ≤ β ≤* *1*）来使用动量更新权重。事实证明，在经过 *W* 的连续多次更新后，*V* 会累积每次更新的一小部分。这一比例由超参数 β 控制，β 也被称为动量（momentum）。

其结果是，使用动量后，训练算法会以更平缓（less wildly）的方式收敛到最小值，如下面的图示：

![](images/Figure_13.4.png)

**图 13.4：使用动量改善搜索收敛**

借用物理运动的隐喻，动量类似于引入了一种质量惯性，它减少了方向的变化，并加快了算法的收敛。

接下来让我们看看如何在梯度下降中实现动量。

## 引入动量

动量可以很容易地通过在 `update()` 方法中加入一个钩子（hook）来实现。考虑我们之前版本的 `update()`：

```
void update(const float learning_rate) {
weight = weight - grad * grad.constant(learning_rate);
}
```

现在，我们可以将其重新定义如下：

```
typedef std::function<Eigen::Tensor<float, 2>(Eigen::Tensor<float, 2>&, float, int)> Optimizer;

Optimizer optimizer;
void update(const float learning_rate, int epoch) {

auto update = optimizer(grad, learning_rate, epoch);
weight = weight + update;
}
```

对象 `optimizer` 持有任意可调用对象（例如 Lambda 表达式、函数或仿函数），我们可以把梯度、学习率和当前的轮次计数（epoch count）传给它，从而得到正确的权重更新。我们可以这样定义默认的更新：

```
template <int _RANK>
class DEFAULT_UPDATE {

public:
Eigen::Tensor<float, _RANK> operator()(Eigen::Tensor<float, _RANK> &grad, float learning_rate, int epoch) {
Eigen::Tensor<float, _RANK> result = grad * grad.constant(-learning_rate);
return result;
}
};
```

在层的初始化中设置它：

```
DenseLayer(Device &device, Eigen::Tensor<float, 2> weight, ActivationFunction<Device, 2> *activation_function) :
Layer<Device, 2, 2>(device, "book.layers.dense"), weight(std::move(weight)), activation_function(activation_function)
{
grad = weight.constant(0);

optimizer = DEFAULT_UPDATE<2>();
}
```

> **注：** 面向对象的实现并非强制。我们也可以通过纯过程化的方案得到类似的结果。

一旦设置好钩子，我们就可以如下定义 `Momentum` 仿函数：

```
template <int _RANK>
class Momentum {
public:

Momentum(float momentum): momentum(momentum) { }
Momentum(): Momentum(0.9) { }

Eigen::Tensor<float, _RANK> operator()(Eigen::Tensor<float, _RANK> &grad, float learning_rate, int epoch) {
if (velocity.size() != grad.size()) {
velocity = grad.constant(0);
}
velocity = velocity * grad.constant(momentum) + grad * grad.constant(-learning_rate);
return velocity;
}

private:
float momentum;
Eigen::Tensor<float, _RANK> velocity;
};
```

最后，我们可以定义一个 setter，在构造层之后设置优化器：

```
DenseLayer<Device> dense(device, initial_weight, new ReLU<Device, 2>(device));
dense.set_optimizer(Momentum<2>());
```

根据 Andrew Ng [4] 的观点，动量总是值得使用的。这意味着，如果我们用简单的梯度下降来训练模型，使用动量总是有帮助的，它会让收敛到最小值的速度更快。

近年来，另外两种优化策略也流行起来：RMSProp 和 Adam。接下来我们先描述 RMSProp。

## 引入 RMSProp

与 Momentum 类似，RMSProp [5] 也使用了"记忆之前更新"的概念来影响后续的更新。不过，记忆因子的计算方式有所不同。

再次考虑给定学习率 η 和权重梯度 ∇W 时权重 W 的更新。在 RMSProp 中，权重更新由以下表达式 [6] 得到：

![eq](images/eq315.jpg)

我们可以这样理解最后一个公式：

![eq](images/eq413.jpg)

或者，甚至可以写成：

![eq](images/eq513.jpg)

最后一个公式与原始的更新规则公式相似。区别在于我们使用的是经过修正的学习率，而不是原始的学习率 η。这种使用修正后学习率的做法，使得 RMSProp 这类算法被称为自适应学习率（adaptive learning rate）算法。自适应学习率算法非常可取，因为为一个常数学习率选择正确的取值通常是一个非常困难且耗时的决策。因此，使用一个能够在训练过程中自适应调整学习率的鲁棒算法，通常是一个好的选择。

接下来让我们看看如何实现 RMSProp。

### RMSProp 实现

与 Momentum 类似，我们可以像下面这样定义一个 `RMSProp` 仿函数：

```
template <int _RANK>
class RMSProp {

public:

RMSProp(float beta): beta(beta) { }
RMSProp(): RMSProp(0.9) { }

Eigen::Tensor<float, _RANK> operator()(Eigen::Tensor<float, _RANK> &grad, float learning_rate, int epoch) {
if (S.size() != grad.size()) {
S = grad.constant(0);
}
S = S * grad.constant(beta) + grad * grad * grad.constant(1.f - beta);
Eigen::Tensor<float, _RANK> result = grad * (S + S.constant(1e-5)).rsqrt() * grad.constant(-learning_rate);
return std::move(result);
}

private:
float beta;
Eigen::Tensor<float, _RANK> S;
};
```

`rsqrt()` 提供逐元素（coefficient-wise）的平方根倒数：

![eq](images/eq615.jpg)

> **注：** 我们加入了一个小的正常数 ε = 1e-5 以避免除以零。

深度学习界发现，RMSProp 是一种有效的训练方法，适用于广泛应用领域的真实模型，其重要性仅逊于 Adam（下一节将介绍的优化器）。

## 引入 Adam

Adam [7] 于 2014 年提出，凭借在基准测试或实际产品开发中取得的令人印象深刻的成果，迅速获得了科学界与工业界的关注。因此，除了 RMSProp 和随机梯度下降（stochastic gradient descent，SGD）这两种仍被普遍使用的算法之外，人们常常把 Adam 视为梯度下降训练时的默认优化器。

Adam 可以看作 RMSProp 与 Momentum 的结合 [8]：

![eq](images/eq712.jpg)

变量 *t* 代表第 *t* 个轮次计数。β1 和 β2 是两个超参数，通常分别设为 0.9 和 0.999。Adam 的作者推荐使用 0.001 的学习率。

### Adam 实现

我们可以用与实现 RMSProp 和 Momentum 相同的方式来实现一个 `Adam` 仿函数：

```
template <int _RANK>
class Adam {

public:

Adam(float beta1, float beta2): beta1(beta1), beta2(beta2) { }
Adam(): Adam(0.9, 0.999) { }

Eigen::Tensor<float, _RANK> operator()(Eigen::Tensor<float, _RANK> &grad, float learning_rate, int epoch) {
if (V.size() != grad.size()) {
V = grad.constant(0);
}
if (S.size() != grad.size()) {
S = grad.constant(0);
}
if (epoch <= 0) {
epoch = 1; // 避免 nan
}
V = V * grad.constant(beta1) + grad * grad.constant(1.f - beta1);
S = S * grad.constant(beta2) + grad * grad * grad.constant(1.f - beta2);

auto _V = V * V.constant(1.f/(1.f - std::pow(beta1, epoch))); // 校正前几个轮次的偏差
auto _S = S * S.constant(1.f/(1.f - std::pow(beta2, epoch))); // 校正前几个轮次的偏差

Eigen::Tensor<float, _RANK> result = _V * (_S + S.constant(1e-5)).rsqrt() * grad.constant(-learning_rate);
return std::move(result);
}

private:
float beta1;
float beta2;
Eigen::Tensor<float, _RANK> V;
Eigen::Tensor<float, _RANK> S;
};
```

> **注：** 同样地，我们使用了一个小的常数 ε=1e-5 来提升数值稳定性。

Adam 融合了其他算法的优点，提供快速且高质量的搜索收敛，使得该算法成为在研究和工业环境中训练模型时一个非常流行的选择。

在下一节中，我们将使用 MNIST 作为基准，比较梯度下降、动量、RMSProp 和 Adam 的性能。

## 实验：比较优化器

优化器的选择是我们在开始训练一个新模型时最常遇到的问题之一。在本实验中，我们将使用 MNIST 作为基准，通过比较优化器、小批量（mini-batch）和学习率的不同配置，来模拟这一场景。

### 模型架构

在本实验中，我们假设使用下面描述的这一 CNN（卷积神经网络）架构：

![](images/Figure_13.5.png)

**图 13.5：实验所用的卷积网络**

该网络由七层组成，具体如下：

| Layer（层） | Input（输入） | Output（输出） | Number of trainable parameters（可训练参数数量） |
|---|---|---|---|
| Reshape 层（重塑层） | 784 | 28x28x1 | 0 |
| Convolution 2D（二维卷积） | 28x28x1 | 26x26x32 | 288 |
| Maxpooling 2D（二维最大池化） | 26x26x32 | 13x13x32 | 0 |
| Dropout（DropOut） | 13x13x32 | 13x13x32 | 0 |
| Flatten（展平） | 13x13x32 | 5408 | 0 |
| Dense（全连接层） | 5408 | 128 | 692,224 |
| Softmax（柔性最大值） | 100 | 10 | 1000 |

表 13.2：模型架构

要实现这个模型，我们可以定义一个 `Model` 类：

```
template <typename Device>
class Model {

public:

//...

private:
ReshapeLayer<DEVICE, 2, 4> *input_layer;
Conv2DLayer<Device> *conv2d;
MaxPooling<DEVICE> *maxpooling;
DropoutLayer<DEVICE, 4, GEN> *dropout;
FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<Device> *dense;
SoftmaxCrossEntropyLayer<Device> *output_layer;

};
```

其构造函数定义如下：

```
Model(Device &device) {
const int x_width = 28;
const int x_height = 28;

const int kernel_size = 3;
const int filters = 32;
const int channels = 1;

const int hidden_neurons = 128;
const int num_classes = 10;
const bool use_bias = true;

input_layer = new ReshapeLayer<Device, 2, 4>(device, std::vector<Eigen::Index>{x_width, x_height, 1});

Tensor_4D kernels(kernel_size, kernel_size, channels, filters);
glorot_uniform_initializer(rng, kernels);
conv2d = new Conv2DLayer(device, kernels, use_bias, new ReLU<Device, 4>(device), std::vector<int>{0, 0, 0, 0});

maxpooling = new MaxPooling(device, 2);

dropout = new DropoutLayer<DEVICE, 4, GEN>(device, 0.2, rng);

const int half_width = (x_width - kernel_size + 1) / 2;
const int half_height = (x_height - kernel_size + 1) / 2;
const int flatten_size = half_width * half_height * filters;

flatten = new FlattenLayer<DEVICE, 4>(device);

Tensor_2D WD(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, WD);
dense = new DenseLayer(device, WD, use_bias, new ReLU<Device, 2>(device));

Tensor_2D WC(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, WC);
SoftmaxCrossEntropyLayer<Device> * softmax = new SoftmaxCrossEntropyLayer(device, WC, use_bias);
output_layer = softmax;

}
```

卷积层和全连接层使用 ReLU 作为激活函数。输出层是一个特殊的自定义全连接层，它使用 softmax 作为激活函数，并使用交叉熵代价函数来计算梯度。

> **注：** 在第 10 章"编码反向传播算法"中我们学到，softmax 激活与交叉熵损失的组合简化了计算，降低了计算梯度的计算时间复杂度。

输入层由一个转换函数组成，用于将数据集提供的线性输入重塑为单通道的 28x28 网格：

```
input_layer = new ReshapeLayer<Device, 2, 4>(device, std::vector<Eigen::Index>{28, 28, 1});
```

我们可以通过设置每个可训练层，将模型设为使用 Momentum：

```
void set_momentum() {
conv2d->set_kernels_optimizer(Momentum<4>());
dense->set_weight_optimizer(Momentum<2>());
softmax->set_weight_optimizer(Momentum<2>());
}
```

> **注：** 将每一层设置为使用不同类型的优化器并无问题，不过通常更常见、也更推荐的做法是对所有可训练层使用同一种优化器类型。

现在，我们可以将 `forward()` 定义为 `Model` 类的一个方法：

```
void forward(const Eigen::Tensor<float, 2> &input) {
input_layer->forward(input);
conv2d->forward(input_layer->get_output());
maxpooling->forward(conv2d->get_output());
dropout->forward(maxpooling->get_output());
flatten->forward(dropout->get_output());
dense->forward(flatten->get_output());
output_layer->forward(dense->get_output());
}
```

同样地，我们可以定义 `backward()`：

```
void backward(const Eigen::Tensor<float, 2> &upstream) {
output_layer->backward(upstream, true);
dense->backward(output_layer->get_downstream(), true);
flatten->backward(dense->get_downstream(), true);
dropout->backward(flatten->get_downstream(), true);
maxpooling->backward(dropout->get_downstream(), true);
conv2d->backward(maxpooling->get_downstream(), false);
}
```

还有 `update()`：

```
void update(const float learning_rate, int epoch) {
conv2d->update(learning_rate, epoch);
dense->update(learning_rate, epoch);
output_layer->update(learning_rate, epoch);
}
```

> **注：** 只有拥有可训练参数的层才必须调用 update(…)。

模型定义好之后，我们就可以使用 MNIST 数据集来训练它。与本书前面的例子类似，我们可以用一个训练循环来训练这个模型，如下所示的训练流程：

```
template <typename Device, typename MODEL>
void training(MODEL &model, const Tensor_2D &training_images, const Tensor_2D &training_labels,
const Tensor_2D &validation_images, const Tensor_2D &validation_labels, Device &device,
const int MAX_EPOCHS, const int minibatch_size, const float learning_rate) {

CategoricalCrossEntropy cost_fn;

int epoch = 0;
while (epoch < MAX_EPOCHS) {

auto begin = high_resolution_clock::now();

int steps = 0;

Batches batches(rng, minibatch_size, &training_images, &training_labels);

Batch<2, 2>* batch = batches.next();

while (batch) {

model.forward(batch->X);
model.backward(batch->T);
model.update(learning_rate, epoch + 1);

batch = batches.next();
steps++;
}

auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);

auto validation_pred = model.predict(validation_images);
float validation_acc = accuracy(validation_labels, validation_pred);

float validation_loss = cost_fn.evaluate(validation_labels, validation_pred);

std::cout
<< "epoch:" << "\t"
<< epoch << "\t"
<< "\tvalidation_loss:" << "\t"
<< validation_loss
<< "\tvalidation_acc:" << "\t"
<< validation_acc
<< "\n";

epoch++;

}

}
```

这个函数把训练数据集划分为若干个小批量。对于每一个小批量，程序循环调用 `forward()`、`backward()` 和 `update()` 方法：

```
while (batch) {

model.forward(batch->X);
model.backward(batch->T);
model.update(learning_rate, epoch + 1);

batch = batches.next();
steps++;
}
```

生成的批次数取决于小批量的大小。在下面的例子中，我们调用 training() 并传入 minibatch_size = 32：

```
int main(int, char **)
{
auto [training_images, training_labels, validation_images, validation_labels] = load_mnist("data/mnist");
std::cout << "Data loaded!\n";
std::cout << "training_images: " << training_images.dimensions() << "\n";
std::cout << "training_labels: " << training_labels.dimensions() << "\n";
std::cout << "validation_images: " << validation_images.dimensions() << "\n";
std::cout << "validation_labels: " << validation_labels.dimensions() << "\n\n";

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
Eigen::ThreadPoolDevice device(&tp, threads);

std::cout << std::setprecision(4);

const int MAX_EPOCHS = 10;

Model model(device);
model.set_momentum();

training(model, training_images, training_labels, validation_images, validation_labels, device, MAX_EPOCHS, 32, 0.001);

return 0;
}
```

运行这一配置，我们会得到类似下图的結果：

![](images/Figure_13.6.png)

**图 13.6：使用动量训练模型**

注意，在这次执行中，我们把学习率设为 0.001，并使用了 Momentum。

由于权重初始化和小批量随机调度的随机性，每次运行的结果可能有所不同。因此，为了对实际性能有一些把握，我们应该多次运行训练，并对结果进行汇总，如下一节所示。

### 比较不同小批量配置下的模型性能

在机器学习中，我们常说训练深度学习模型更多是一门艺术，而非确定性的科学。事实证明，机器学习模型的训练需要调优大量超参数，其中有些相互关联，有些则互不相关。

因此，如何调优超参数主要取决于直觉和经验。本实验旨在提供一些洞见，说明小批量大小、学习率和优化器的选择如何影响训练的质量。

#### 使用多种小批量配置

在实验的第一部分，我们将使用固定的学习率 0.001 和不同的小批量大小：16、512 和 4096 来训练模型。对于每种配置，我们训练模型五次并取平均值：

```
std::vector<int> batch_sizes {16, 512, 4096};

for (int i = 0; i < 5; ++i) {

std::cout << "\n=== Run #" << i << "\n\n";

for (int minibatch_size : batch_sizes) {

Model model(device);
model.set_momentum();

std::cout << "minibatch_size: " << minibatch_size << "\n";
training(model, training_images, training_labels, validation_images, validation_labels, device, MAX_EPOCHS, minibatch_size, 0.001);
}

}
```

我们可以用 RMSProp 重复这一过程：

```
for (int minibatch_size : batch_sizes) {

Model model(device);
model.set_rmsprop();
//...
}
```

或者用 Adam：

```
for (int minibatch_size : batch_sizes) {

Model model(device);
model.set_adam();

//...
}
```

现在，我们可以比较每种优化器的性能。下面的图表展示了结果：

![](images/Figure_13.7.png)

**图 13.7：以批量大小 16 训练模型**

当批量大小为 16 时，使用 Adam、RMSProp 或 Momentum 的性能大致相同。让我们看看当小批量大小增加到 128 时会发生什么：

![](images/Figure_13.8.png)

**图 13.8：以批量大小 512 训练模型**

在批量大小为 512 时，性能略有差异。将批量大小增加到 4096 提供了更多证据：

![](images/Figure_13.9.png)

**图 13.9：以批量大小 4096 训练模型**

这些图表表明，至少就验证准确率而言，Adam 是不同小批量配置下最佳的优化器。实际上，在这一实验的第一部分中，小批量的大小对其他模型的影响更为显著。

下一节展示了在固定小批量大小、使用不同学习率数值训练模型时的平均性能。

### 比较不同学习率下的模型性能

在实验的这部分，我们把小批量大小固定为 32，并使用不同的学习率来训练模型：0.01、0.001 和 0.0001。

```
std::vector<float> learning_rates {0.01, 0.001, 0.0001};

for (int i = 0; i < 5; ++i) {

std::cout << "\n=== Run #" << i << "\n\n";

for (float learning_rate : learning_rates) {

Model model(device);
model.set_momentum();

std::cout << "learning_rate: " << learning_rate << "\n";
training(model, training_images, training_labels, validation_images, validation_labels, device, MAX_EPOCHS, 32, learning_rate);
}

}
```

同样地，我们用 RMSProp、Adam 以及不使用优化器（no optimizer）来重复这一过程。下面的图表（图 13.10、图 13.11 和图 13.12）展示了结果：

![](images/Figure_13.10.png)

**图 13.10：以学习率 0.01 训练模型**

![](images/Figure_13.11.png)

**图 13.11：以学习率 0.001 训练模型**

![](images/Figure_13.12.png)

**图 13.12：以学习率 0.0001 训练模型**

同样地，即使 Momentum 和 RMSProp 也颇具竞争力，Adam 仍然主导了整体表现。事实上，这些图表表明 Adam 对学习率和批量大小的变化更具鲁棒性。

值得注意的是，尽管 Adam 在本实验中取得了最佳性能，但我们不能就假定 Adam 是优化器方面的唯一选择。在实践中，我们必须通过实验来检查不同的配置，包括小批量大小、学习率、正则化、优化器等，从而找到能给出最佳结果的设置。

## 本章小结

本章介绍了梯度下降算法的三种重要变体：Momentum、RMSProp 和 Adam。我们了解到，标准梯度下降在收敛速度上并非最优。正因如此，我们引入了 Momentum，它利用惯性来减少更新的方向变化；以及 RMSProp 和 Adam，它们采用自适应调整学习率的方法来改善算法的收敛。

本章完成了我们对主要深度学习算法与组件的总体介绍。接下来的章节将给出一个计算机视觉（computer vision，CV）方面的案例研究，以及本书迄今所介绍的技术。

## 练习

1. 考虑下面规则 [10] 所描述的 Nesterov 动量（Nesterov's momentum）[9]：

![eq](images/eq813.jpg)

在一个 `NesterovMomentum` 优化器中实现这一规则，并使用 MNIST 将其性能与标准的 `Momentum` 优化器进行比较。

2. 优化器 Adagrad [11] 是 RMSProp 的前身。考虑它的规则 [3]：

![eq](images/eq95.jpg)

在一个 `Adagrad` 优化器中实现这一规则，并使用 MNIST 将其性能与 `RMSProp` 优化器进行比较。你能列举出使用 Adagrad 而非 RMSProp 的一些缺点吗？

## 参考文献

[1] David Jordan, Level curves, MIT 18.02SC Multivariable Calculus, Fall 2010, available at **https://www.youtube.com/watch?v=uaHiAxFESc4&ab_channel=MITOpenCourseWare**

[2] B. T. Polyak. Some methods of speeding up the convergence of iteration methods. USSR Computational Mathematics and Mathematical Physics, 4(5):1–17, 1964.

[3] Ian J. Goodfellow, Yoshua Bengio and Aaron Courville, Deep Learning Book, MIT Press, 2016, *Chapter 8, Optimization for Training Deep Models*.

[4] Andrew Ng, Gradient Descent with Momentum (C2W2L06), available at **https://www.youtube.com/watch?v=k8fTYJPd3_I&ab_channel=DeepLearningAI**

[5] Geoffrey Hinton, Neural Networks for Machine Learning, Coursera, 2012, available at **https://www.cs.toronto.edu/%7Etijmen/csc321/slides/lecture_slides_lec6.pdf**

[6] Andrew Ng, RMSProp (C2W2L07), available at **https://www.youtube.com/watch?v=_e-LFe_igno&ab_channel=DeepLearningAI**

[7] Diederik P. Kingma, Jimmy Ba, Adam: A Method for Stochastic Optimization, 2014.

[8] Andrew Ng, Adam Optimization Algorithm (C2W2L08), available at **https://www.youtube.com/watch?v=JXQT_vxqwIs&ab_channel=DeepLearningAI**

[9] Ilya Sutskever, James Martens, George Dahl, Geoffrey Hinton, On the importance of initialization and momentum in deep learning, 2013.

[10] TensorFlow, tf.keras.optimizers.experimental.SGD, available at **https://www.tensorflow.org/api_docs/python/tf/keras/optimizers/experimental/SGD**

[11] Duchi, J., Hazan, E., & Singer, Y. Adaptive subgradient methods for online learning and stochastic optimization, 2011.


# 第 14 章　计算机视觉模型入门

## 引言

本章开启了本书的最后一部分，介绍深度学习最重要的应用领域之一：计算机视觉。我们将讨论计算机视觉是如何推动深度学习发展的，以及深度学习又是如何深刻地改变了计算机视觉领域的。此外，我们还将探讨专门为图像领域生成增强数据（augmented data）的技术，例如旋转、颜色变换等。

## 本章结构

以下是本章的总体路线图：

- 本章的实验
- 计算机视觉
- 计算机视觉任务的类型
- 数据增强
- 实验：将数据集增强应用于 Dogs x Cats 数据集

## 学习目标

本章将展示如何着手处理计算机视觉模型，教你如何加载、修改并使用图像数据。读完本章后，你将学会如何在自己的项目中使用一种或多种计算机视觉变换来实现数据增强。

## 本章的实验

本章仅包含一个实验：

| ID（编号） | Description（描述） |
|---|---|
| Exp-14.1 | 将数据集增强应用于 Dogs x Cats 数据集 |

Table 14.1: 章节实验列表

## 计算机视觉

计算机视觉（computer vision）是计算机科学的一个分支领域，致力于研究并开发用于获取、处理、分析、存储和生成图像与视频等数字媒体的方法 [1][2]。如今，计算机视觉因 DALL-E2 [3] 等生成式 AI 系统的成果而广为人知。这些系统能够依据文本形式的自然语言输入，自动生成令人惊叹的图像。请参考下图：

![](images/Figure_14.1.png)

Figure 14.1: Images automatically generated by DALL-E2

尽管生成式 AI 近期的进展确实引人注目，但计算机视觉的发展其实已经持续了更长的时间。例如，我们可以把老式数码相机中的人脸检测功能，视为计算机视觉走入人们日常生活的一个重要里程碑。

本书侧重于使用计算机视觉来分析和提取图像中的语义信息，这有时被称为判别式 AI（discriminant AI）。请看下图 [4]：

![](images/Figure_14.2.png)

Figure 14.2: Using YOLO v5 to detect objects.

在这个例子中，一个名为 YOLO v5 [5] 的算法执行了一项称为目标检测（object detection）的任务。在目标检测中，程序会找出图像中语义对象的类别（标签）和边界框（bounding-box）坐标。实时执行多标签目标检测，是计算机视觉与深度学习成功结合所催生的现代应用之一。

### 计算机视觉应用示例

在深度学习出现之前，人们已经开发了多种方法，用来从图像中检测复杂结构。一种流行的方案是模板匹配（template matching）。请看以下示例 [6]：

![](images/Figure_14.3.png)

Figure 14.3: Using OpenCV template matching

在这个例子中，一个使用 OpenCV 实现的模板匹配算法检测出了图像中的人脸。这种方案的问题在于，它还需要更强的鲁棒性，以应对噪声、光照干扰、姿态变化、阴影、遮挡等反复出现的图像特征。正是在这一点上，深度学习开始发挥作用。

### 在计算机视觉中使用 ML 模型

使用 ML（机器学习）模型来改进计算机视觉系统的想法一点也不新鲜。到目前为止，在本书中，我们使用了原始的（vanilla）神经网络，基于 MNIST 数据集执行手写数字识别。尽管传统的多层网络可以用来完成这一特定任务，但我们不能把 MNIST 看作一个真正的现实世界计算机视觉问题的范例。下面列出了使 MNIST 偏离真实世界计算机视觉任务的若干方面：

- 在 MNIST 中，每张图像都是一个 *28x28* 像素的网格，这与分辨率为 *640x480*、*1920x768* 甚至更高的真实世界图像相比非常小。
- 在 MNIST 中，每张图像都是灰度图。真实世界的图像是多通道彩色图像，具有三个或更多通道，例如 RGB、HSV 或 CMYK。
- 在 MNIST 中，每个数字都位于图像中央。在真实世界的图像中，语义对象的位置和姿态是变化的。
- 在 MNIST 中，对象是二维的手写数字。在真实图像中，对象通常是用二维视角表现的二维（应为三维——译注，按原文）对象。
- 在 MNIST 中，每个标签是 0-9 这十个可能数字之一。而某些图像数据集有 80、1000 甚至更多种不同的标签。

在实践中，使用老式神经网络来解决现实生活中的计算机视觉问题，会导致运行缓慢且表现连大致良好都达不到的方案。事实上，最早的一批深度学习模型正是为了解决这些问题而开发的。尤其是卷积神经网络（convolutional neural networks），最初就是为执行计算机视觉任务而开发的 [7]。

### 从计算机视觉早期历史中汲取的教训

在转入对现代模型的讨论之前，我们先来谈谈那些推动新技术决策的前序步骤。在这一背景下，计算机视觉早期最重要的教训之一是：利用特定的应用特征（或标记）可以更直观地完成任务。例如，下面这个人脸检测器 [8] 在开发时，参考了人脸的拓扑标记，例如眉毛、鼻子、眼睛、脸颊等。

![](images/Figure_14.4.png)

Figure 14.4: The first and second features selected to detect faces (adapted from the original Viola/Jones paper)

> **注：** 请注意，人脸检测（face detection）是指在图像中找出一张人脸。不要将其与人脸识别（face recognition）混淆，后者是为已检测到的人脸分配一个标识符的任务。

在下面的代码中，我们仅使用 OpenCV 的内置函数来检测图像中的人脸：

```
void detect_face(cv::Mat &image, cv::CascadeClassifier &face_detector)
{
cv::Mat gray;
cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
cv::equalizeHist(gray, gray);

std::vector<cv::Rect> faces;
face_detector.detectMultiScale(gray, faces);
cv::Mat dest = image.clone();
for (int i = 0; i < faces.size(); i++) {
cv::Rect &face = faces[i];
cv::rectangle(dest, cv::Point(face.x, face.y), cv::Point(face.x + face.width, face.y + face.height), cv::Scalar(0, 0, 255), 4);
}
cv::imshow(“Face detection”, dest);
cv::waitKey();
}
```

我们可以用如下程序调用这个函数：

```
int main(int, char**) {

std::string haar_cascade_path = “haarcascade_frontalface_alt.xml”;
cv::CascadeClassifier face_detector;
if(!face_detector.load(haar_cascade_path)) {
throw std::invalid_argument(“Haar cascade file not found”);
}

std::string image_path = “my_image.jpg”;
cv::Mat image = cv::imread(image_path, cv::IMREAD_COLOR);
if(image.empty()) {
throw std::invalid_argument(“Image file not found”);
}

detect_face(image, face_detector);

return 0;
}
```

将此程序应用于一张普通图像，得到如下结果：

![](images/Figure_14.5.png)

Figure 14.5: Using Haar Cascade classifiers to detect faces

这段代码使用了一种称为 Haar 级联分类器（Haar Cascade classifier）的原始模型方案。与深度学习模型类似，Haar 级联分类器也可以通过迭代训练算法，利用正例和反例进行训练。

> **注：** 使用 Haar 级联分类器的代码已包含在本书的代码仓库中。

这些老式分类器的问题在于它们泛化能力不佳，在面对诸如阴影或旋转之类的变化时表现很差。例如，如果我们用同一张图像但旋转 90 度后再次运行人脸检测程序，会得到如下结果：

![](images/Figure_14.6.png)

Figure 14.6: Failing to detect faces in a rotated image using a Haar Cascade classifier.

这一次，级联分类器不再能检测出图像中的任何人脸。这个故事给我们的教训是：基于老式 Haar 级联分类器的方案，可以在定义明确的配置下利用特定应用的标记来完成简单任务，但对于更复杂的任务或具有挑战性设置的任务却并不适用。

对旋转、颜色、光照、阴影和姿态等特征变化的鲁棒性的缺失，多年来一直推动着新模型的研究，最终催生了深度学习。

深度学习改变了我们在计算机视觉程序中构建 ML 模型的方式。正如我们在下一章将看到的那样，利用深度学习，我们可以训练具有多个层的深度模型，直接从数据中自动提取标记和模式（例如形状和纹理）。尤其是卷积的权值共享能力，促成了对旋转或平移变化具有鲁棒性的现代深度学习模型的诞生。以如下图像为例，其中的人脸检测算法即便面对不同的姿态和尺寸也能检测到人脸：

![](images/Figure_14.7.png)

Figure 14.7: Example of massive face detection using deep learning [9]

人脸检测只是被深度学习彻底改变的任务中的一个例子。下一节将列出其他一些借助深度学习达到最先进水平（state-of-art）的计算机视觉系统的相关示例。

## 计算机视觉任务的类型

这里我们列出一些最常见的计算机视觉任务类型：

- 分类（Classification）：在分类任务中，模型以一张图像作为输入，输出一个代表该图像所关联的一个或多个类别的索引。在下一章中，我们将开发一个分类器，用来判断图像中的动物是猫还是狗。在只有两种可能性的情况下，该分类器被称为二分类器（binary classifier）。
- 情感分析（Sentimental analysis）：本质上，情感分析是作为一个分类器来实现的。模型接收一张人物图像，并为其分配以下标签之一：高兴、中性、悲伤等。
- 安全（Safety）：计算机视觉模型的一个流行用途是检测不安全的行为，例如在驾驶时使用手机，或者疲劳/瞌睡驾驶。
- 监控（Surveillance）：门禁控制、入侵检测、流程违规等。
- 手势检测（Gesture detection）：手势检测也与分类类似。在手势检测中，程序使用一组（基于时间的）图像序列来识别一个手势。例如，一个人拿着手机，与一个人转动头部去看手机，两者是不同的。
- 三维重建（3D-reconstruction）：在三维重建中，程序使用两张或更多图像的组合来估计对象的三维结构。某些深度学习模型可以仅以一张图像作为输入，就构建出逼真的三维重建结果。
- 姿态估计（Pose estimation）：在姿态估计中，计算机视觉程序试图求出对象的多自由度（multi-dof）矩阵。例如，给定一张人物图像，程序尝试估计这个人正在看的方向。
- 目标定位（Object localization）：目标定位是指找出图像中单个对象的边界框坐标。通常情况下，程序除了给出边界框坐标外，还会提供一个标签。因此，目标定位可以看作是一个回归器和一个分类器的组合。
- 图像分割（Image segmentation）：在图像分割中，图像被转换为更小的凸或非凸区域。表示这些区域的常规方式是使用掩码（mask）。例如，给定一张包含 A、B 两个人的图像，你可以定义一个掩码来表示属于 A 的像素，再用另一个掩码来表示属于 B 的像素。
- 年龄估计（Forensis）：多年来，计算机视觉一直被用于估计人们看起来更年轻或更年老的样子。这一应用已被用于帮助家庭寻找失散的亲属，以及帮助警方寻找罪犯。
- 生成式图像（Generative imagery）：近年来，生成式 AI 通过提供由计算机生成的逼真或超现实图像，彻底改变了娱乐、游戏、摄影和广告等行业。
- 制造业（Manufacturing）：将计算机视觉用于工业应用，使得原本只能由人执行的任务可以由机器来完成。特别地，用于检测生产线上的故障、缺失部件和缺陷的系统，是所谓工业 4.0（Industry 4.0）革命的一部分。

![](images/Figure_14.8.png)

Figure 14.8: Example of image segmentation

这份清单只是迄今为止已知的计算机视觉应用的一小部分。在本书的最后这一部分，我们将探索一些使用深度学习的计算机视觉实践示例。

## 数据增强

数据在深度学习中扮演着核心角色。没有数据就不可能开发深度学习模型。幸运的是，如今数据并不难找。有多个公开可用的数据集可以用作基准，或用于商业项目的开发。如果数据尚未标注，我们可以利用互联网服务以相对较低的成本手动标注我们的数据集。即便如此，迟早你会遇到一个问题：需要更多的数据，但又无法获取新的样本。对于这样的场景，我们可以使用数据增强。

我们最早是在第 11 章"欠拟合、过拟合与正则化"（*Chapter 11, Underfitting, Overfitting, and Regularization*）中引入数据增强的。在那章中，我们学习了如何对 MNIST 中的部分样本应用随机旋转，以获得新的样本。旋转只是我们用来生成增强样本的众多方式之一。让我们在下面的实验中探索其他方式。

## 实验：将数据集增强应用于 Dogs x Cats 数据集

在这个实验中，我们将使用 Dogs x Cats 数据集 [10]。顾名思义，该数据集由狗和猫的图像组成。下图展示了该数据集中一些猫的样本图像：

![](images/Figure_14.9.png)

Figure 14.9: Some images of cats from the dataset

类似地，下图展示了一些狗的样本：

![](images/Figure_14.10.png)

Figure 14.10: Some images of dogs from the dataset

我们将在下一章更详细地探讨这个数据集。到目前为止，我们想学习的是如何使用 OpenCV 来加载和修改这些图像。在本书的代码仓库中，你可以找到 `load_dogs_x_cats_dataset()` 工具函数的实现：

```
int main(int, char **) {

auto [training_data, validation_data] = load_dogs_x_cats_dataset("data/dogs_x_cats/PetImages", rng);
std::cout << "Data loaded!\n";
std::cout << "training: " << training_data.dimensions() << "\n";
std::cout << "validation: " << validation_data.dimensions() << "\n";
// ...
return 0;
}
```

一旦加载完图像，我们就可以进一步学习如何对它们进行变换，并生成我们的增强数据。

### 调整图像尺寸

查看这些图像，你可能会发现它们的大小各不相同：*98x162*、*500x375* 等。在训练模型之前，我们必须对它们进行处理，以获得分辨率相近的图像。然而，有些图像是横向的，有些是纵向的。那么，我们怎样才能把它们设置为相同的分辨率呢？解决办法是把图像居中放置到一种灰色边框中，如下图所示：

![](images/Figure_14.11.png)

Figure 14.11: Arrangement of images with different sizes to fit frames of 244x244 pixels

在居中化之后，每张图像都变成了 *244x244* 的大小，尽管它们现在大多带有水平或垂直的灰色填充（padding）。请注意，这一修改会应用于所有图像。下面的代码实现了这一变换：

```
cv::Mat dest(cv::Size(IMAGE_SIZE, IMAGE_SIZE), CV_8UC3, cv::Scalar(255/2, 255/2, 255/2));
cv::Mat image = cv::imread(image_path, cv::IMREAD_COLOR);
std::string text = "Unavailable";
if (!image.empty()) {

float f;
if (image.cols >= image.rows) {
f = IMAGE_SIZE / static_cast<float>(image.cols);
} else {
f = IMAGE_SIZE / static_cast<float>(image.rows);
}
cv::Mat resized;
cv::resize(image, resized, cv::Size(), f, f, cv::INTER_LINEAR);

int left = (IMAGE_SIZE - resized.cols) / 2;
int top = (IMAGE_SIZE - resized.rows) / 2;

resized.copyTo(dest(cv::Rect(left, top,resized.cols, resized.rows)));

std::string text = "Cat";
if (label.compare("0")) {
text = "Dog";
}
}
int font = cv::FONT_HERSHEY_DUPLEX; double scale = 1.;
int baseline = 0; int thickness = 2;
cv::Size text_size = cv::getTextSize(text, font, scale, thickness, &baseline);
cv::Point text_pos((dest.cols - text_size.width)/2, (dest.rows - text_size.height)/2);
cv::putText(dest, text, text_pos, font, scale, cv::Scalar(0, 255, 0), thickness);

cv::imshow(title, dest);
```

这段代码的输出如图所示：

![](images/Figure_14.12.png)

Figure 14.12: Examples of program output

### 翻转与旋转

翻转和旋转是最常见的增强类型。在 OpenCV 中翻转图像非常简单：

```
cv::Mat flip(const cv::Mat &src) {
cv::Mat result = cv::Mat(src.rows, src.cols, CV_8UC3);
cv::flip(src, result, 1);
return result;
}
```

请看这个函数在图像上应用的以下示例：

![](images/Figure_14.13.png)

Figure 14.13: Flipping an image horizontally with OpenCV

你可以对图像进行水平翻转、垂直翻转，或者两者同时进行。请参阅 OpenCV 文档 [11] 以获取关于 `cv::flip()` 的更多信息。

旋转图像需要多做一些工作：

```
cv::Mat rotate(const cv::Mat &src, double angle) {
cv::Mat result = cv::Mat(src.rows, src.cols, CV_8UC3);
cv::Point2f pc(src.cols/2., src.rows/2.);
cv::Mat rotationMatrix = cv::getRotationMatrix2D(pc, angle, 1.0);
cv::warpAffine(src, result, rotationMatrix, src.size());
return result;
}
```

我们可以在下图中找到使用这个函数的示例：

![](images/Figure_14.14.png)

Figure 14.14: Rotating an image by 45 degrees around its center

### 模糊图像

OpenCV 有两个用于模糊图像的函数：`cv::blur` 和 `cv::GaussianBlur`。在下面的示例中，我们使用 `GaussianBlur`：

```
cv::Mat blur(const cv::Mat &src) {
cv::Mat result = cv::Mat(src.rows, src.cols, CV_8UC3);
cv::GaussianBlur(src, result, cv::Size(11, 11), 0, 0);
return result;
}
```

下图展示了将模糊应用于一张图像的结果：

![](images/Figure_14.15.png)

Figure 14.15: Using GaussianBlur to an image

### 缩放与平移图像

事实上，对图像应用缩放（zoom）就是调整图像的大小。要缩小（zoom out），图像会变小；放大（zoomed in）时，图像会变大。我们必须注意让图像适配原始的图像分辨率：

```
cv::Mat zoom(const cv::Mat &src, double by) {
cv::Mat resized;
cv::resize(src, resized, cv::Size(), by, by);
cv::Mat result(cv::Size(src.rows, src.cols), CV_8UC3, cv::Scalar(255/2, 255/2, 255/2));
if (by >= 1) {
int left = (resized.cols - src.cols)/2;
int width = src.cols;
int top = (resized.rows - src.rows)/2;
int height = src.rows;
resized(cv::Rect(left, top, width, height)).copyTo(result);
} else {
int left = (src.cols - resized.cols)/2;
int width = resized.cols;
int top = (src.rows - resized.rows)/2;
int height = resized.rows;
resized.copyTo(result(cv::Rect(left, top, width, height)));
}
return result;
}
```

下图展示了对图像应用缩放的一个示例：

![](images/Figure_14.16.png)

Figure 14.16: Zoom out an image by 50%

除了放大/缩小，我们还可以移动图像，或者从技术角度说，对图像进行平移（translate）。OpenCV 有一个名为 `cv::warpAffine()` 的内置函数用于平移图像。另一种方案是裁剪图像，并将其放置到期望的位置：

```
cv::Mat translate(const cv::Mat &src, int left, int top) {
cv::Mat result(cv::Size(src.cols, src.rows), CV_8UC3, cv::Scalar(255/2, 255/2, 255/2));

int src_left = 0;
int dest_left = left;
if (left < 0) {
src_left = -left;
dest_left = 0;
}
int src_top = 0;
int dest_top = top;
if (top < 0) {
src_top = -top;
dest_top = 0;
}
int width = src.cols - std::abs(left);
int height = src.rows - std::abs(top);
src(cv::Rect(src_left, src_top, width, height)).copyTo(result(cv::Rect(dest_left, dest_top, width, height)));

return result;
}
```

下图展示了使用上述函数平移后的图像：

![](images/Figure_14.17.png)

Figure 14.17: Translating an image 40 pixels right and 50 pixels down.

### 改变亮度

光照是实际机器视觉项目中较难处理的特征之一。为了提升这些系统的泛化性能、从而获得更鲁棒的方案，一个有用的技巧是使用通过增大或减小亮度来修改的增强样本。

在 OpenCV 中，我们可以通过应用一种称为伽马校正（gamma correction）的变换来实现：

```
cv::Mat gamma_correction(const cv::Mat &src, float gamma) {
cv::Mat result = cv::Mat(src.rows, src.cols, CV_8UC3);

cv::Mat lookUpTable(1, 256, CV_8U);
uchar* p = lookUpTable.ptr();
for( int i = 0; i < 256; ++i) {
p[i] = cv::saturate_cast<uchar>(pow(i / 255.0, gamma) * 255.0);
}

cv::LUT(src, lookUpTable, result);

return result;
}
```

将此函数应用于一张图像的结果如下所示：

![](images/Figure_14.18.png)

Figure 14.18: Applying gamma correction to change the image brightness

### 改变颜色空间

颜色在计算机视觉中是一个复杂而又棘手的话题。RGB 颜色空间是表示数字图像的标准，但这并不意味着它是数字媒体的最佳表示方式。通常，RGB 在其 3 个像素中的每一个上都以 0-255 的范围来定义。这些值通常会被归一化，方法是将每个像素除以 255，从而得到 0-1 范围内的值。

> **注：** 默认情况下，OpenCV 使用 BGR（而非 RGB）来表示彩色图像。

生成增强样本的一种有用方式是改变图像的颜色空间。考虑下面这个将图像从 BGR 转换为 HSV 颜色空间的函数：

```
cv::Mat hsv(const cv::Mat &src) {
cv::Mat result = cv::Mat(src.rows, src.cols, CV_8UC3);
cv::cvtColor(src, result, cv::COLOR_BGR2HSV);
return result;
}
```

将此函数应用于一张图像会产生有趣的结果：

![](images/Figure_14.19.png)

Figure 14.19: Changing the image color space from BGR to HSV

这种变换模拟了不同的光照条件，往往对模型训练在正则化方面产生有益的影响。

在实践中，数据增强代码会使用某种统计分布来抽取随机数，用以决定对生成新增强样本应用哪种变换。下一节将讨论如何在我们的项目中应用数据增强的一些重要方面。

### 应用数据增强

使用数据增强时，首先要考虑的问题是：在哪里应用数据增强。这个问题的显然答案是：训练数据。正如本书迄今所讨论的，小数据会对模型的训练产生很大的不利影响，而更多的数据，即便是增强数据，也能帮助训练避免过拟合，并取得更好的泛化性能。

我们能在验证数据集中使用增强数据吗？是的，可以。考虑这样一种情况：我们应用平移，把对象从图像中心移向外围区域。假设我们只对训练图像应用这种变换，而不对验证图像应用。在这种情况下，我们就无法判断模型是否学会了如何处理边缘处的对象。此时，解决办法是同样在验证数据中使用增强。

无论如何，我们都不能把来自训练数据集的增强数据用于验证数据集，反之亦然。为了使泛化估计（generalization estimate）可靠，我们不允许以任何方式用来自训练数据集的样本污染验证数据集，即使它们是增强样本也不行。

### 增强后的标签

有时，对样本应用增强并不会改变它的标签或标注。例如，翻转一张猫的图像，很可能得到的仍是一张猫的图像。然而，旋转数字 6 的图像会得到数字 9。请参考下图：

![](images/Figure_14.20.png)

Figure 14.20: On the left is the original image. On the right is the augmented instance obtained by rotation

假设图像带有位置标注，例如边界框坐标。在这种情况下，当我们在图像空间中进行翻转、旋转、缩放或执行任何结构性变换时，必须注意将标注更新到新的坐标。请参考下图：

![](images/Figure_14.21.png)

Figure 14.21: An instance of number 9 in MNIST rotated by 180 degrees

> **注：** 关于调整增强样本标签/标注的问题，将在第 17 章"开发目标定位系统"（*Chapter 17, Developing an Object Localization System*）中讲解。

### 我们需要多少数据增强？

数据基数（data cardinality）在统计学、机器学习和深度学习中也是一个有争议的话题。归根结底，数据的可获得性、项目需求、过拟合问题以及领域专家知识，应当综合起来考虑，以确定需要多少增强样本。一些常见场景包括：

- 数据百分比：定义一个固定的待增强数据百分比，例如 20% 或 40%。
- 固定倍数：对于原始数据集中的每个样本，系统生成固定数量的增强样本。例如，对于每张图像，你应用 90、180 和 270 度的三次旋转，从而为每个源样本生成三个增强样本。

在某些实现中，系统不是加入新样本，而是利用某种概率分布，用增强样本替换原始记录。这最后一种方法将在下一章中讲解。

### 离线数据增强与在线数据增强

你可以加载数据集，对样本随机应用变换，并将新的样本和原始样本一起存储，从而创建新的增强数据集。这称为离线数据增强（offline data augmentation）。然而，如今执行在线数据增强（online data augmentation）正变得越来越普遍。在在线数据增强中，你是在训练循环执行期间即时（on the fly）生成增强样本。

离线数据增强有两个主要优点：

- 易于检查增强数据，并排查错误或失误（例如把六变成九）。
- 在训练期间没有生成被修改样本所带来的额外处理开销。

离线数据增强的主要缺点是缺乏后续的随机化（posterior randomization）。由于新的增强数据现在是静态的，每次训练执行都使用相同的数据。问题在于，当数据增强过程偶然注入了某种偏差时，它会影响到基于该数据构建的所有模型。

相比之下，在在线数据增强中，增强样本是即时定义的，也就是说，是在训练期间定义的。在线数据增强的主要缺点包括：

- 计算成本：选择一种或多种用于构造增强样本的变换，通常是通过某种随机分布来完成的。随机生成的代价在计算资源方面并不低廉，可能会显著拖慢整体训练速度。此外，样本变换本身也可能代价高昂。在计划使用在线数据增强时，必须将执行随机化的成本与执行样本变异的成本一并考虑。
- 可观测性缺失（Leak of observability）：由于样本是即时构建的，检查它们是否被正确构建就更具挑战性。某些平台，例如 YOLO v5，会存储一份增强样本的日志，仅仅是为了确保样本和标签被正确生成。

在线数据增强的优势在于，由于不存在静态偏差，泛化能力得到了提升。每一次运行，训练都使用一组不同的增强样本，这带来了对任何特定配置的有益解耦。我们可以轻松地添加/删除/更改增强流程，而无需重建所有训练数据。此外，虽不太重要但也值得一提，它不需要额外的存储空间来保存增强数据。

如今，在线数据增强的使用已变得更加普遍。不过，一些公司仍在其数据管道中使用离线数据增强。

## 本章小结

本章介绍了计算机视觉领域，重点关注深度学习在执行目标检测等具有挑战性的计算机视觉任务中的作用。我们讨论了在采用深度学习之前，老式计算机视觉中所使用的策略，例如 Haar 级联分类器。我们讨论了那些老式算法为计算机视觉领域引入的重要策略和思路。

本章还涵盖了使用 OpenCV 实现数字图像变换的内容，重点在于定义数据增强管道。

在下一章中，我们将使用深度学习和本章所涉及的计算机视觉变换，开发一个图像分类器。

## 练习

1.	考虑以下 OpenCV 函数 HoughCircles [12]：

`1.	``void`` ``cv::HoughCircles``(InputArray image, OutputArray circles, ``int`` method, ``double`` dp, ``double`` minDist, ``double`` param1 = ``100``, ``double`` param2 = ``100``, ``int`` minRadius = ``0``, ``int`` maxRadius = ``0``) `

根据 OpenCV 文档，该函数使用一种称为霍夫变换（Hough transform）[12] 的算法在灰度图像中查找圆。使用 OpenCV，编写一个程序，利用 HoughCircles 函数在图像中查找圆。

2.	用几行文字解释上一题练习中所使用的霍夫（Hough）算法。

3.	考虑以下 OpenCV 函数 cornerHarris [13]：

`1.	``void`` ``cv::cornerHarris`` (InputArray src, OutputArray dst, 
``int`` blockSize, ``int`` ksize, ``double`` k, ``int`` borderType = BORDER_DEFAULT)`

根据 OpenCV 文档，该函数实现了 Harris 角点检测器（Harris corner detector）：

![](images/Figure_14.22.png)

Figure 14.22: Applying Harris corner detection to perform chessboard recognition

使用 OpenCV，编写一个程序，利用 cornerHarris 函数在图像中查找角点。

4.	用几行文字解释 cornerHarris 函数的工作原理。

5.	在深度学习出现之前的 2008 年，OpenCV 捆绑了一组三种人脸识别算法 [14]：

•	Eigenfaces（特征脸）

•	Fisherfaces（费舍尔脸）

•	Local Binary Patterns Histograms（局部二值模式直方图）

解释这些算法的工作原理，着重说明与基于深度学习的人脸识别方案相比，它们的方法存在哪些局限性。

## 参考文献

[1] Dana H. Ballard; Christopher M. Brown. Computer Vision, Prentice Hall, 1982.

[2] Szeliski., Computer Vision: Algorithms and Applications, 2010.

[3] DALL-E2, OpenAI, available at **https://openai.com/dall-e-2**

[4] Luiz d'Oleron, yolov5-opencv-cpp-python, available at **https://github.com/doleron/yolov5-opencv-cpp-python**

[5] Glenn Jocher, Ultralytics YOLOv5, available at **https://github.com/ultralytics/yolov5**

[6] OpenCV Template Matching, available at **https://docs.opencv.org/3.4/d4/dc6/tutorial_py_template_matching.html**

[7] Le Cun at all, Backpropagation applied to handwritten zip code recognition,1989.

[8] Viola, P; Joes, M. "Rapid object detection using a boosted cascade of simple features", 2001.

[9] Qengineering, YoloV5 face Raspberry Pi 4, available at **https://github.com/Qengineering/YoloV5-face-ncnn-RPi4**

[10] Dogs vs. Cats dataset, available at **https://www.kaggle.com/c/dogs-vs-cats**

[11] OpenCV, Operations on arrays, available at **https://docs.opencv.org/3.4/d2/de8/group__core__array.html**

[12] OpenCV, Hough Circle Transform, available at **https://docs.opencv.org/3.4/d4/d70/tutorial_hough_circle.html**

[13] OpenCV Harris corner detector, available at **https://docs.opencv.org/4.x/d4/d7d/tutorial_harris_detector.html**

[14] OpenCV Face Recognition with OpenCV, available at **https://docs.opencv.org/4.x/da/d60/tutorial_face_main.html**

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者的交流会话：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 15 章　开发图像分类器

## 引言

分类器是机器学习模型执行的最常见任务类型，在人工智能系统的发展中起着关键作用。本章展示如何构建并训练一个真实的图像分类器，使用受 VGG16 架构启发的卷积神经网络对猫狗图像进行分类。本章还将讨论使用海量图像数据集训练模型时面临的现实挑战。特别地，我们将通过引入一种异步机制，在训练循环中实时加载并向训练循环提供数据，从而解决无法装入计算机主内存的超大数据集的处理问题。

## 本章结构

本章涵盖的主题顺序如下：

- 本章的实验
- 图像分类器简介
- 案例研究
- 异步加载小批量
- 实验 1：使用 Dogs x Cats 数据集训练分类器
- 实验 2：使用 DropOut
- 实验 3：使用数据增强

## 学习目标

本章阐述了使用深度学习开发图像分类系统的过程。读者在阅读本章并执行相关实验后，将学习到使用本书迄今讨论的深度学习组件与技术开发真实图像分类器的步骤与实际挑战。

## 本章实验

本章包含以下三个实验：

| ID | 描述（Description） |
|---|---|
| Exp-15.1 | 使用 Dogs x Cats 数据集训练分类器 |
| Exp-15.2 | 使用 DropOut 训练 |
| Exp-15.3 | 使用数据增强训练 |

表 15.1：本章实验列表

## 图像分类器简介

图像分类器是一类使用数字图像作为输入的专用分类器。在动手构建我们的第一个计算机视觉系统之前，先来理解这些算法的关键点。

### 分类器简介

在机器学习的意义上，分类器是给定对象的特征后为其分配一个或多个类别的系统 [1]。

分类——为对象指定类别的行为——对我们人类来说是一项非常自然的任务。事实上，我们经常以极高的性能完成诸如对物体进行分类之类的任务，而无需任何显著的训练或努力。

人工智能的主要目标之一，是开发能够以与人类相当（或更好）的性能执行此类任务的系统。

很难确切地确定人脑是如何以及做了什么来解决分类这类任务的。解决这一谜题的第一步，是定义对象得以表示的环境。我们称之为特征空间。

让我们用一个具体的例子来说明这些概念。考虑我们早已熟悉的 Iris 数据集的如下散点图：

![](images/Figure_15.1.png)

**图 15.1：绘制 Iris 数据集**

我们首次在“第 7 章，定义激活函数”中介绍了 Iris 数据集。你应该记得，该数据集只有 150 条记录，每条记录包含四个特征和一个标签。这些特征是：

- 花萼长度（Sepal length）
- 花萼宽度（Sepal width）
- 花瓣长度（Petal length）
- 花瓣宽度（Petal width）

标签是以下类别（或分类）之一：

- 山鸢尾（Setosa）
- 变色鸢尾（Versicolour）
- 维吉尼亚鸢尾（Virginica）

注意，前面的散点图只使用了两个特征：花瓣长度和花瓣宽度。因此，在这个简化示例中，这两个特征构成了特征空间。再次观察同一张图。在这张新图中，我们加入了两条决策边界 [2]，将特征空间划分为三个区域：

![](images/Figure_15.2.png)

**图 15.2：三维特征空间中的决策超平面**

定义这三个区域的动机如图所示：我们希望将每个类别的样本分开。注意，这两条决策边界并未实现完全分离：有三个变色鸢尾（versicolor）样本落在上方边界之上的区域，三个维吉尼亚鸢尾（virginica）样本落在上方边界之下的区域。另外，请注意山鸢尾（setosa）类别可以被下方的决策边界完全分离。因此，如果我们使用这两条决策边界对样本进行分类，就会出现六次错误，准确率为（原文数值缺失）。

在模型术语中，决策边界是超曲面或决策面，将特征空间划分为两个或更多子区域。在每个这样的区域内，样本就其特征而言被视为等价的，因此我们可以将它们归入同一类别。

最常见的决策面类型是超平面。我们可以将超平面视为线性几何结构。例如，在前面使用 Iris 数据集的二维示例中，两条决策边界都是直线。在三维特征空间中，决策面是位于三维空间中的规则平面。请查看以下图形（图 15.3 和图 15.4）：

![](images/Figure_15.3.png)

**图 15.3：三维特征空间中的决策超平面**

![](images/Figure_15.4.png)

**图 15.4：同一图表，不同视角**

> **注：** 上面这两幅图表示的是相同的数据和相同的超平面。我们只是用不同的角度来展示，以便更易于可视化。

尽管图中的平面看起来是有限的（像矩形），但它们实际上是无限的，将整个空间划分为三个分离的区域。每个区域定义一类，使得同一区域内的样本具有相同的标签（尽管三个变色鸢尾样本和三个维吉尼亚鸢尾样本违反了这一规则，导致了误分类）。

Iris 数据集是线性决策边界提供大致良好分离的一个例子。下一节讨论系统的线性与非线性。

### 非线性系统

超平面能够提供良好分离的系统有一个专门的名称。我们称之为线性可分系统。线性可分系统非常好，因为它们易于表示、建模、计算与拟合。然而，并非所有系统都是线性可分的。例如，考虑以下合成的圆形数据：

![](images/Figure_15.5.png)

**图 15.5：合成生成的圆形数据**

无法使用单个超平面将 A 类样本与 B 类样本分开。对于这样的问题，我们可以使用非线性决策边界：

![](images/Figure_15.6.png)

**图 15.6：圆形决策边界**

现在，我们可以使用圆的几何性质来定义一个分类器，判断一个样本属于 A 类还是 B 类。在这个特例中，还有另一种选择：我们可以应用向极坐标的变换：

![](images/Figure_15.7.png)

**图 15.7：将圆形数据转换为极坐标**

现在，问题显然可以通过直线 *radius = 1* 线性分离。

尽管向极坐标的变换在这个特例中有效，但不存在将一般非线性系统转化为线性系统的通用方法。事实上，大多数非线性数据如果不损失大量信息就无法转化为线性。总之，非线性系统是一种现实，我们必须找到直接应对它们的方法。

使用非线性数据所面临的挑战推动了开发更强大模型的努力，最终催生了诸如深度学习等技术。

### 万能近似定理

将这些决策边界视为函数，我们需要一种方法来从数据中表示并拟合它们，而这正是神经网络的设计目标。1989 年，一位名为 George Cybenko 的数学家兼教授发现，在某些约束下，定义在紧子集上的任何连续函数都可以由单隐藏层神经网络以任意精度逼近 [3]。这一发现被称为万能近似定理。请参考下图：

![](images/Figure_15.8.png)

**图 15.8：单隐藏层网络示例**

尽管该定理并未指明如何训练网络，甚至未指明该层需要多少个神经元才能达到给定精度，但它有力地支持了在线性与非线性系统中都使用神经网络来表示决策边界。

然而，如果定理指出单隐藏层网络强大到足以表示任何函数，那为什么我们还需要具有数十或数百层的深度网络呢？

这个问题的答案不再依赖于数学系统的理论性质，而是依赖于更实际的、面向工程的问题：训练的可行性。事实证明，当我们面对复杂问题（例如计算机视觉任务）时，将网络划分为更多层会使训练更容易（成为可能）。我们可以使用针对特定任务的层类型，组合多个以层次化方式工作的层，从而学习如何从检测原始特征一直到复杂的语义对象。试图用一个单隐藏层来满足所有这些需求，从工程角度来看是不可行的。

在下一节中，我们将介绍本章的案例研究，在该研究中，我们将开发一个图像分类器来判断一张图片中是猫还是狗。

## 案例研究

在本章中，我们将使用类似于下图所示的卷积神经网络，为 Dogs x Cats 数据集构建一个图像分类器：

![](images/Figure_15.9.png)

**图 15.9：具有一个 VGG 风格单元（unit）的模型**

该网络使用了一种受 VGG16 架构启发的计算单元。该单元由一个卷积层、一个 ReLU 激活函数和一个最大池化层顺序组成。与 VGG 一样，卷积使用 *3x3* 卷积核，最大池化层使用分辨率为 2、步幅为 2。

我们可以将多个单元按顺序堆叠以构建更深的网络。例如，考虑具有以下两个单元的模型：

![](images/Figure_15.10.png)

**图 15.10：具有两个 VGG 单元的模型**

当然，我们可以堆叠更多单元以实现更深的模型。网络的最后一部分是几个全连接层（dense 层）的序列，通常称为网络的“顶端”（top）。在本书后面，我们将学习到，只需替换其顶端，就可以复用一个预训练网络来执行新任务。

在本案例研究中，我们的目标是使用 Dogs x Cats 数据集训练具有三个单元之类的模型，以构建一个图像分类器。然而，在进入模型的训练阶段之前，我们必须考虑使用大型图像数据集的一些问题与实际挑战。这些方面将在下一节中介绍。

### 图像数据集的实际挑战

到目前为止，在本书中，我们仅使用一个图像数据集示例来训练模型，即 MNIST 数据集。MNIST 是一个相对较小的数据集，包含 60,000 个样本，每个样本是一个 *28x28x1* 的网格，即一个非常小的 *28x28* 灰度像素图像。压缩后的数据集包仅占 37 MB 存储空间。然而，将这一数据加载到计算机主内存需要 *60,000x28x28x1x4 = 188,160,000* 字节，即接近 180 MB。请参考下图：

![](images/Figure_15.11.png)

**图 15.11：Dogs x Cats 中的图像与 MNIST 中的图像对比**

对于 Dogs x Cats 数据集，我们约有 25,000 张尺寸不一的 3 通道图像，压缩成一个 851.6 MB 的文件。假设平均分辨率为 *150x150*，将完整数据集加载到计算机主内存所需的总内存为 *25,000x150x150x3x4 = 12,000,000,000* 字节，约 11.2 GB，对某些用户来说这是一笔令人望而却步的内存开销。即使你的计算机能够承受这一内存占用，迟早你也会遇到无法装入你计算资源的数据集。例如，ImageNet 的训练打包文件有 138 GB 数据。

的确，将完整数据集保存在内存中是一种资源浪费。正如在第 12 章“实现交叉验证、小批量（Mini Batching）与模型评价指标”中所学，我们学会了如何使用小批量来训练模型。在小批量方法中，每次只需将一小片数据——即小批量——加载到内存中。因此，我们不需要一次性将完整数据集加载到内存，而只需加载小批量并将其提供给训练算法。这实际降低了内存占用，使得在普通机器上训练无限大的数据集成为可能。

当然，使用这种方法会引入其他问题。事实证明，即便在现代固态硬盘上，磁盘的 IO 操作所花费的时间也远长于主内存的读取操作。结果，在每个轮次中同步加载小批量数千次或数百次会拖慢算法速度，使得这种方法变得无用。此处的解决方案是使用一种称为异步 IO 的替代技术，如下文所述。

### Dogs x Cats 数据集

Dogs x Cats 数据集曾是 Kaggle [4] 上一项挑战赛的一部分，旨在开发一种区分狗与猫的算法。根据该网站，该数据集是使用丢失宠物照片创建的更大动物图像集合的一小部分子集。

本实验使用的 Dogs x Cats 数据集约有 25k 张图像，其中近 50% 是猫的图像，50% 是狗的图像。请在下图中查看其中一些图像：

![](images/Figure_15.12.png)

**图 15.12：Dogs x Cats 数据集中的猫图像示例**

我们在“第 14 章，引入计算机视觉模型”中讨论了该数据集的一些特征。与 MNIST 不同，Dogs x Cats 中的数据相当具有挑战性，存在诸如破损或空白图像、畸变、遮挡以及各种异常值等棘手问题。请在下方查看一小部分有问题的样本：

![](images/Figure_15.13.png)

**图 15.13：Dogs x Cats 数据集中有问题的样本示例**

注意，第一张图像只是一张空白图片。虽然破损的图像本应尽早被移除，但总体而言，我们将这些质量问题视为检验算法能否妥善处理异常值与噪声的机会。因此，我们保留这些有问题的图像在数据集中。

由于固定的网络顶端，我们需要固定输入图像的尺寸。我们将使用标准的 VGG 图像尺寸（*224x224*）来训练模型，用于本章后面的三个实验。

> **注：** 图像越大，训练越慢。因此，可以随意将图像尺寸缩小到 200 或 180。

真实世界图像数据集中的一个常见问题是，图像往往具有不同的分辨率。此外，有些图像是纵向的，有些是横向的。这里有两种选择：拉伸或居中。两种方法的结果可见于下图：

![](images/Figure_15.14.png)

**图 15.14：拉伸或居中图像使其成为方形**

拉伸和居中都会得到一张方形图像。区别在于拉伸造成的畸变，以及为居中图像而添加的空白填充。在 OpenCV 中，使图像变为方形很简单：

```
void make_image_square(cv::Mat &src, cv::Mat &dest) {

const int max_size = std::max(src.cols, src.rows);

dest = cv::Mat(cv::Size(max_size, max_size), CV_8UC3, cv::Scalar(255/2,255/2,255/2));

int left = (max_size - src.cols) / 2;
int top = (max_size - src.rows) / 2;

cv::Mat dest_roi = dest(cv::Rect(left, top, src.cols, src.rows));
src.copyTo(dest_roi);
}
```

> **注：** 在实验过程中，我们会将图像拉伸为 *224x224* 像素的方形图像。

### 相关工作与基准

该数据集中的质量问题使其成为真实世界图像数据的一个良好首例，使得 Dogs x Cats 近年来成为深度学习界积极研究的对象。特别地，*Jason Brownlee* 使用 Google TensorFlow 通过该数据集训练了多个卷积网络 [5]。

关于预期结果，Kaggle 报告称 80% 的准确率为当前最优水平 [6]。然而，我们认为这是一个过时的数字。因此，我们更倾向于使用 Jason 的分数作为参考。请参考下表：

| 模型（Model） | 拓扑结构（Topology） | 验证准确率（Validation accuracy） |
|---|---|---|
| 裸机（Bare metal） | 3 个 VGG 风格单元 | 80.184% |
| DropOut | 3 个 VGG 风格单元 + 3 个 DropOut 层 | 81.279% |
| 数据增强（Data augmentation） | 3 个 VGG 风格单元 + 数据增强 | 85.816% |

表 15.2：Jason 的分数

在接下来的章节中，我们将遵循与 Jason 相同的步骤，使用 Dogs x Cats 数据集训练模型。也就是说，我们也将执行三个实验：使用 Dogs x Cats 数据集训练原始模型、使用 DropOut 训练模型，以及最后使用数据增强训练模型。

在开始模型训练之前，有一些要点我们需要讨论，例如，在普通的家用计算机基础设施上使用千兆字节级的大型数据集训练模型所面临的挑战。

## 异步加载小批量

将整个数据集加载到计算机内存中，仅对小型数据集有效。如果数据集为中等或更大规模，这种方法并非训练模型的备选方案。

事实上，人们有时将完整数据集加载到内存中，仅仅是因为按需加载数据会大幅拖慢算法训练速度。然而，如果我们有一个千兆字节大小的数据集，这种方法就是次优的；而如果数据集非常庞大（100GB 或更多），则完全不切实际。

请考虑以下训练算法同步执行的示意图：

![](images/Figure_15.15.png)

**图 15.15：同步训练执行示意图**

如果加载每个小批量的开销并不显著，那么大多数时间里，算法将消耗可用的处理时间来拟合模型，这是理想的情况。然而，与 CPU 或 GPU 处理速度相比，从磁盘加载数据通常非常缓慢。因此，使用这种同步 IO 策略会显著降低算法的整体收敛时间，即使系统中仍有处理单元时间在空闲，也会降低训练速度。此问题的解决方案是使用异步 IO，如下图所示：

![](images/Figure_15.16.png)

**图 15.16：使用异步 IO 的训练执行示意图**

在这新的执行方式中，在首次加载之后，系统将在并行加载下一个小批量的同时，计算当前（先前已加载）小批量的数据。结果，在处理完当前小批量后，系统可以立即开始处理下一批，从而持续利用系统的处理资源并缩短整体训练时间。

这种方法很有用，因为它在不影响模型质量的情况下加快了算法速度。此外，实现它一点也不难。实现这种机制的典型方法是使用一种古老而有效的策略，称为生产者-消费者。

### 使用生产者-消费者实现异步 IO

生产者-消费者最早由著名的荷兰计算机科学家 *Edsger Dijkstra* [7] 提出。顾名思义，在生产者-消费者中，我们有两个角色：生产者和消费者。在我们的应用中：

- 生产者加载小批量
- 消费者使用小批量训练模型

由于我们需要生产者和消费者并行（或并发）运行，我们将使用两个 C++ 线程来实现这种方法：

- 消费者是默认的主线程，它消费批次以训练模型；
- 生产者是一个守护线程，它加载批次。

请考虑以下并行批处理控制器的实现：

```
enum BATCH_STATUS {AVAILABLE, IN_USE, UNAVAILABLE};

template<typename Generator>
class ParallelBatches {

public:
// ...

private:
int batch_size;
const Eigen::Tensor<std::string, 2> *training_data;

int num_registers;
std::vector<int> indexes;
int index_pointer;

int buffer_size;
std::vector<Batch<4,2>> buffer;
std::vector<BATCH_STATUS> buffer_status;
int read_pointer = 0;
int write_pointer = 0;
bool done;

std::mutex _mutex;
std::condition_variable _cond_var;

};
```

这个类类似于第 12 章“实现交叉验证、小批量（Mini Batching）与模型评价指标”中使用的批处理控制器。不过，它有一些重要的修改。

首先，我们将缓冲区定义为批次的向量：

```
std::vector<Batch<4,2>> buffer;
```

这不仅允许预加载一个批次，还可以预加载多个批次。buffer_size 属性定义了预加载批次的数量。为了避免不必要的内存写操作，我们可以将该缓冲区实现为循环缓冲区 [8]，这是缓冲数据流的一种编码标准。请查看以下示意图：

![](images/Figure_15.17.png)

**图 15.17：循环缓冲区示意图**

如上图所示，循环缓冲区的实现需要两个指针：写指针和读指针：

```
int read_pointer = 0;
int write_pointer = 0;
```

如果缓冲区中的某个批次尚未被正确加载，我们就不能读取它。同样，我们不能覆盖缓冲区中尚未被读取的批次。为了控制缓冲区中读和写操作，我们需要一组标志来保存缓冲区中批次的状态：

```
enum BATCH_STATUS {AVAILABLE, UNAVAILABLE};
std::vector<BATCH_STATUS> buffer_status;
```

一旦设置了循环缓冲区，我们就可以从中读取批次：

```
Batch<4,2>* next() {

Batch<4,2>* result = nullptr;

auto begin = high_resolution_clock::now();

std::unique_lock<std::mutex> lock(_mutex);
_cond_var.wait(lock, [&]{ return (done || (buffer_status[read_pointer] == AVAILABLE)); });
auto end = high_resolution_clock::now();
auto duration = duration_cast<milliseconds>(end - begin);
waiting_time += duration.count();

if (buffer_status[read_pointer] == AVAILABLE) {
result = &buffer[read_pointer];

read_pointer = (read_pointer + 1) % buffer_size;
}

lock.unlock();
return result;
}
```

这个方法的关键点在于：

```
std::unique_lock<std::mutex> lock(_mutex);
_cond_var.wait(lock, [&]{ return (done || (buffer_status[read_pointer] == AVAILABLE)); });
```

这里，我们使用 `std::mutex` 和 `std::condition_variable` 来在两个条件都为假时锁定当前线程：

done

buffer_status[read_pointer] == AVAILABLE

如果这两个条件中至少有一个为真，则执行继续到下一行。如果 buffer_status[read_pointer] == AVAILABLE 为真，则该方法递增 read_pointer，并返回指向缓冲区位置的指针。该批次指针将像往常一样提供给训练算法。在批次被处理之后，算法必须调用 `release()` 函数：

```
void release(Batch<4,2>* batch) {
int index = std::distance(buffer.data(), batch);
buffer_status[index] = UNAVAILABLE;
_cond_var.notify_one();
}
```

以通知生产者该批次最终已被消费且不再可用。

与此同时，生产者线程正尝试加载新批次以填满缓冲区：

```
std::thread producer([&]() {
while(!done) {
load_batch();
}
});

producer.detach();
```

调用 producer.detach() 将该线程转变为守护线程。守护线程是不可连接的，意味着该线程在完成时会静默地自动连接（join）。

load_batch() 定义如下：

```
void load_batch(){
std::unique_lock<std::mutex> lock(_mutex);
_cond_var.wait(lock, [&]{ return (done || (buffer_status[write_pointer] == UNAVAILABLE)); });

if (!done) {
load_batch_helper();
}

lock.unlock();
_cond_var.notify_one();
}
```

生产者同样使用 `std::mutex` 和 `std::condition_variable` 来控制其执行。当两个条件都为假时，它将被锁定：

done

buffer_status[write_pointer] == UNAVAILABLE

一旦这两个条件中至少有一个为真，生产者就可以继续执行下一行。如果 buffer_status[write_pointer] == UNAVAILABLE 为真，则至少存在一个可填充的槽位：

```
void load_batch_helper() {
int index = indexes[index_pointer];
index_pointer++;
int begin = index * batch_size;
int end = std::min(begin + batch_size, num_registers);
int length = end - begin;
Eigen::array<Eigen::Index, 2> offset = {begin, 0};
Eigen::array<Eigen::Index, 2> extent = {length, training_data->dimension(1)};
Eigen::Tensor<std::string, 2> slice = training_data->slice(offset, extent);
Batch<4,2> & batch = buffer[write_pointer];
fill_batch(slice, batch);
buffer_status[write_pointer] = AVAILABLE;
write_pointer = (write_pointer + 1) % buffer_size;
done = index_pointer >= indexes.size();
}
```

load_batch_helper() 中的代码类似于我们在第 12 章中加载批次的方式。这里的主要区别在于循环缓冲区的使用，我们将其设置如下：

buffer_status[write_pointer] = AVAILABLE

这会向消费者标记该槽位最终可用于消费，意味着该批次可用于训练模型（或验证模型）。

在下一节中，当我们使用这个批处理控制器执行反向传播时，我们会意识到训练循环拟合模型所花费的实际时间，远远长于加载批次所花费的时间。因此，异步加载批次绝对是值得的，它可以缩短整体时间。

注意，不同的 IO 系统、硬盘和处理单元组合可能取得不同的结果。

> **注：** ML 工程师的工作，大多是在有限的真实计算机架构中寻找执行高需求算法的实用方法。

算法的最终速度是由底层计算机基础设施、处理负载以及为喂养算法而如何处理内存的组合所决定的。缓慢的执行需要更长时间才能收敛。在实践中，如果训练过于缓慢，等待更好的收敛所需的时间通常是不可接受的，这最终会导致糟糕的模型。

既然我们已经理解了如何使用异步 IO 来喂养训练算法，就可以进入下一节，重点关注模型在验证损失和准确率方面的性能。

## 实验 1：使用 Dogs x Cats 数据集训练分类器

让我们从遵循本章前面描述的模型架构的三单元模型开始。考虑以下模型：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 512;
const int num_classes = 2;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
glorot_uniform_initializer(rng, kernels_0);
conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<4>());

maxpooling_0 = new MaxPooling(device, 2);

Tensor_4D mask_0(1, IMG_SIZE/2, IMG_SIZE/2, 16);

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
glorot_uniform_initializer(rng, kernels_1);
conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<4>());

maxpooling_1 = new MaxPooling(device, 2);

Tensor_4D mask_1(1, IMG_SIZE/4, IMG_SIZE/4, 32);

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
glorot_uniform_initializer(rng, kernels_2);
conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<4>());

maxpooling_2 = new MaxPooling(device, 2);

Tensor_4D mask_2(1, IMG_SIZE/8, IMG_SIZE/8, 64);

flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * reduced_image_size * kernels_2.dimension(3);

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
dense = new DenseLayer(device, W1, new ReLU<2>());
Tensor_2D mask(1, 512);

Tensor_2D W2(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, W2);
output_layer = new SoftmaxCrossEntropyLayer(device, W2);

}

// ...

private:
const int IMG_SIZE;
Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DenseLayer<DEVICE> *output_layer;

};
```

该模型有三个单元，每个单元由一个 conv2D 层和一个最大池化层组成。注意，这些层被配置为使用 Adam 作为优化器。我们可以在该模型上对一个批次的样本进行前向传播，如下所示：

```
void forward(const Eigen::Tensor<float, 4> &input) {
conv2d_0->forward(input);
maxpooling_0->forward(conv2d_0->get_output());

conv2d_1->forward(maxpooling_0->get_output());
maxpooling_1->forward(conv2d_1->get_output());

conv2d_2->forward(maxpooling_1->get_output());
maxpooling_2->forward(conv2d_2->get_output());

flatten->forward(maxpooling_2->get_output());
dense->forward(flatten->get_output());
output_layer->forward(dense->get_output());
}
```

同样地，我们可以按如下方式反向传播梯度：

```
void backward(const Eigen::Tensor<float, 2> &upstream) {
output_layer->backward(upstream, true);
dense->backward(output_layer->get_downstream(), true);
flatten->backward(dense->get_downstream(), true);

maxpooling_2->backward(flatten->get_downstream(), true);
conv2d_2->backward(maxpooling_2->get_downstream(), true);

maxpooling_1->backward(conv2d_2->get_downstream(), true);
conv2d_1->backward(maxpooling_1->get_downstream(), true);

maxpooling_0->backward(conv2d_1->get_downstream(), true);
conv2d_0->backward(maxpooling_0->get_downstream(), false);
}
```

最后，更新模型：

```
void update(const float learning_rate, int epoch) {
conv2d_0->update(learning_rate, epoch);
conv2d_1->update(learning_rate, epoch);
conv2d_2->update(learning_rate, epoch);
dense->update(learning_rate, epoch);
output_layer->update(learning_rate, epoch);
}
```

注：最大池化层和展平层不需要调用 update()，因为它们没有可训练的参数需要拟合。

现在，我们可以像往常一样训练这个模型，但这一次，用我们新的并行批管理器替换小批量管理器：

```
using DEVICE = Eigen::ThreadPoolDevice;
using GEN = std::mt19937;
using MODEL = Model<DEVICE, GEN>;

std::random_device rd{};
const auto seed = rd();
GEN rng(seed);
std::cout << "Using seed " << seed << "\n";

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
DEVICE device(&tp, threads);

const int IMAGE_SIZE = 224;

MODEL model(device, rng, IMAGE_SIZE);

const int max_epochs = 10;
const int minibatch_size = 32;
const TYPE learning_rate = 0.001;
bool center_images = false;
const int batch_buffer_size = 3;

std::cout << "Loading the data, please wait!\n";
auto [training_data, validation_data] = load_dogs_x_cats_dataset("data/dogs_x_cats/PetImages", rng, 0.7);
std::cout << "Data loaded!\n";

std::cout << "Using image size " << model.get_IMG_SIZE() << "x" << model.get_IMG_SIZE() << "\n";

std::cout << "Training for " << max_epochs << " epochs\n";

training<DEVICE, GEN, MODEL, BATCH_MANAGER>(model, rng, training_data, validation_data, device, max_epochs, minibatch_size, learning_rate, center_images, batch_buffer_size);
```

这些设置带来的性能如下所示：

![](images/Figure_15.18.png)

**图 15.18：第一个模型的性能**

我们的首次尝试在第 5 个轮次时就以 81.52% 的验证准确率超过了 Kaggle 报告的当前最优性能（80%）。这展示了深度学习在最近几年如何超越了机器学习领域的局面。

> **注：** 本实验的代码可以在本书的代码仓库中找到。

一般来说，单次运行永远不足以得出结论。更好或更差的结果始终可能是偶然的结果。我们应该多次运行训练并汇总损失与准确率，以对结果获得一定的信心。

在本案例研究中，我们将实验重复五次，并对损失和准确率取平均。以下图表显示了结果：

![](images/Figure_15.19.png)

**图 15.19：准确率方面的性能**

查看图表，我们可以发现训练准确率持续增长，而验证准确率稳定在接近 80%。然而，如果我们检查损失行为，会发现训练损失持续下降，而验证损失在第 5 轮及之后开始上升：

![](images/Figure_15.20.png)

**图 15.20：验证损失在第 5 轮之后出现过拟合的迹象**

在“第 11 章，欠拟合、过拟合与正则化”中，我们学到这些图中描绘的行为是过拟合的强烈迹象。如果我们将该模型部署到生产环境中，它将以验证性能而非训练性能运行。

> **注：** 本实验中的代码在多个 CPU 核心上运行，旨在大多数读者的机器上可运行。请参阅第 10 章，了解如何通过使用 CUDA/GPU 运行张量运算来加速训练过程。

为了应对过拟合的影响，在接下来的几节中，我们将测试两种正则化方案：DropOut 和数据增强。

## 实验 2：使用 DropOut

为了避免过拟合，我们可以加入一些 DropOut 层，如下所示：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int x_width = IMG_SIZE;
const int x_height = IMG_SIZE;

const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 512;
const int num_classes = 2;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
glorot_uniform_initializer(rng, kernels_0);
conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<4>());
conv2d_0->set_optimizer(Adam<4>());

maxpooling_0 = new MaxPooling(device, 2);

dropout_0 = new DropoutLayer<DEVICE, 4, GEN>(device, 0.2, rng);

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
glorot_uniform_initializer(rng, kernels_1);
conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<4>());
conv2d_1->set_optimizer(Adam<4>());

maxpooling_1 = new MaxPooling(device, 2);

dropout_1 = new DropoutLayer<DEVICE, 4, GEN>
(device, 0.2, rng);

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
glorot_uniform_initializer(rng, kernels_2);
conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<4>
());
conv2d_2->set_optimizer(Adam<4>());

maxpooling_2 = new MaxPooling(device, 2);

dropout_2 = new DropoutLayer<DEVICE, 4, GEN>
(device, 0.2, rng);

flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * reduced_image_size * kernels_2.dimension(3);

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
dense = new DenseLayer(device, W1, new ReLU<2>());
dense->set_optimizer(Adam<2>());

dropout = new DropoutLayer<DEVICE, 2, GEN>
(device, 0.5, rng);

Tensor_2D W2(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, W2);
output_layer = new SoftmaxCrossEntropyLayer(device, W2);
output_layer->set_optimizer(Adam<2>());
}

// ...

private:
const int IMG_SIZE;
Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;
DropoutLayer<DEVICE, 4, GEN> *dropout_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;
DropoutLayer<DEVICE, 4, GEN> *dropout_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;
DropoutLayer<DEVICE, 4, GEN> *dropout_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DropoutLayer<DEVICE, 2, GEN> *dropout;
DenseLayer<DEVICE> *output_layer;
};
```

注意，我们在最大池化层之后加入了 DropOut 层，例如：

`dropout_0 = ``new`` DropoutLayer<DEVICE, ``4``>(device, ``0.2``);`

在 dense 层之后的另一个 2D DropOut 层：

`dropout = ``new`` DropoutLayer<DEVICE, ``2``>(device, ``0.5``);`

我们不能忘记调整 forward 方法以加入 DropOut 层：

```
void forward(const Tensor_4D &input) {
conv2d_0->forward(input);
maxpooling_0->forward(conv2d_0->get_output());
dropout_0->forward(maxpooling_0->get_output());

conv2d_1->forward(dropout_0->get_output());
maxpooling_1->forward(conv2d_1->get_output());
dropout_1->forward(maxpooling_1->get_output());

conv2d_2->forward(dropout_1->get_output());
maxpooling_2->forward(conv2d_2->get_output());
dropout_2->forward(maxpooling_2->get_output());

flatten->forward(dropout_2->get_output());
dense->forward(flatten->get_output());
dropout->forward(dense->get_output());
output_layer->forward(dropout->get_output());
}
```

还有 backward：

```
void backward(const Tensor_2D &upstream) {
output_layer->backward(upstream, true);
dropout->backward(output_layer->get_downstream(), true);
dense->backward(dropout->get_downstream(), true);
flatten->backward(dense->get_downstream(), true);

dropout_2->backward(flatten->get_downstream(), true);
maxpooling_2->backward(dropout_2->get_downstream(), true);
conv2d_2->backward(maxpooling_2->get_downstream(), true);

dropout_1->backward(conv2d_2->get_downstream(), true);
maxpooling_1->backward(dropout_1->get_downstream(), true);
conv2d_1->backward(maxpooling_1->get_downstream(), true);

dropout_0->backward(conv2d_1->get_downstream(), true);
maxpooling_0->backward(dropout_0->get_downstream(), true);
conv2d_0->backward(maxpooling_0->get_downstream(), false);
}
```

注意，我们不应在预测中加入 DropOut。因此，预测过程保持不变：

```
Tensor_2D predict(const Tensor_4D &input) {
auto y1 = conv2d_0->predict(input);
auto y2 = maxpooling_0->predict(y1);

auto y3 = conv2d_1->predict(y2);
auto y4 = maxpooling_1->predict(y3);

auto y5 = conv2d_2->predict(y4);
auto y6 = maxpooling_2->predict(y5);

auto y7 = flatten->predict(y6);
auto y8 = dense->predict(y7);
auto result = output_layer->predict(y8);
return std::move(result);
}
```

在加入 DropOut 后训练模型，会得到类似如下的结果：

![](images/Figure_15.21.png)

**图 15.21：首次尝试用 DropOut 避免过拟合**

这个结果看起来并不十分理想。训练取得的性能比第一个裸机（bare metal）模型所取得的要低。*可能发生了什么？*

模型似乎在第 7 轮之后仍然过拟合。解决方案是提高一个或多个 DropOut 层的丢弃率。问题是，提高哪些？

体积最大的层是 DropOut 影响最大的层。在我们的模型中，最大的层是网络顶端的第一个 dense 层。改变该层之后 DropOut 层的丢弃率将产生最大的影响。

例如，让我们将最后一个 DropOut 层的比率从 0.5 改为 0.8：

```
dropout = new DropoutLayer<DEVICE, 2, GEN>(device, 0.8, rng);
```

在进行此更改后再次运行训练，最终提供了更好的结果：

![](images/Figure_15.22.png)

**图 15.22：用 DropOut 避免过拟合**

这里首先要指出的是，带 DropOut 的模型需要更多轮次才能收敛。因此，我们将 DropOut 版本训练 25 轮而非 10 轮。使用 DropOut 的另一个要点是，训练受到随机噪声的强烈影响。因此，获得一条平滑单调的验证损失曲线是不可能的。同样值得注意的是，验证损失在最后几轮表现出增长的趋势，这意味着将模型训练更长时间将无益。

> **注：** 请注意，结果可能会有所不同，因为它们依赖于诸如权重初始化、小批量的打乱以及 DropOut 断开等随机因素。

现在，系统达到了 82.36% 的验证准确率，相较于之前的裸机模型有所改进。*我们能做得更好吗？* 我们希望在下一节中使用数据增强取得更好的结果。

## 实验 3：使用数据增强

上一章介绍了使用 OpenCV 生成增强图像样本的几种方法。我们讨论了数据增强的原始概念，即增强后的数据实际被添加到数据集中，增加了可用的样本总数。

本实验使用了一种略有不同、近年来变得非常流行的方法。在这种替代方法中，我们不是添加新生成的样本，而是使用均匀分布来决定何时应用变换，将每个样本替换为（可能）增强后的副本：

```
template<typename Generator>
class Data_Augmentation_ParallelBatches : public ParallelBatches<Generator> {

public:
Data_Augmentation_ParallelBatches(Generator& gen, int batch_size,
const Eigen::Tensor<std::string, 2> *data, int buffer_size, int image_size, bool square_image):
ParallelBatches<Generator>(gen, batch_size, data, buffer_size, image_size, square_image) {
distribution = std::uniform_real_distribution<float>(0.0f, 1.0f);
}

virtual void processing_image(cv::Mat &src, cv::Mat &dest) {

cv::Mat flipped, rotated;

if (distribution(rng) > 0.5) {
flipped = horizontal_flip(src);
} else {
flipped = src;
}

int angle = static_cast<int>((2.f * distribution(rng) - 1.f) * 15);
int vertical_delta = static_cast<int>((2.f * distribution(rng) - 1.f) * src.rows * 0.1);
int horizontal_delta = static_cast<int>((2.f * distribution(rng) - 1.f) * src.cols * 0.1);

dest = rotate_and_translate(flipped, angle, horizontal_delta, vertical_delta);
}

private:
std::uniform_real_distribution<float> distribution;
};
```

上面的类通过重写 processing_image 方法扩展了我们先前的 ParallelBatches 批管理器。我们使用 uniform_distribution 抽取 0 到 1 之间的数字，以 50% 的概率翻转图像。该分布还用于生成最大 10% 的随机垂直和水平平移，以及在 [-15°, 15°] 区间内的旋转。

我们可以查看此过程生成的增强图像示例：

![](images/Figure_15.23.png)

**图 15.23：增强图像示例**

> **注：** 旋转、缩放、平移及其他图像空间变换经常会导致空白区域。在本研究中，我们用灰色像素填充这些区域。

现在，使用增强数据再次训练模型，得到如下性能：

![](images/Figure_15.24.png)

**图 15.24：用数据增强避免过拟合**

增强数据带来的有益影响在这里是明显的。模型在最后一个轮次达到了 87.47% 的验证准确率。有几个要点需要强调：

- 这个数据增强示例中的模型类似于第一个裸机模型。也就是说，这种情况下的唯一正则化是由数据增强提供的。
- 该模型训练了 40 轮，没有任何过拟合的迹象。很有可能将该模型训练更多轮次会取得更好的性能。
- 使用增强数据训练模型的表现优于仅使用 DropOut。不过，这一发现不应被视为一般规律。

就比较而言，本案例研究中的验证性能与 Jason Brownlee 在其工作中报告的并无显著差异，尽管他使用了略有不同的设置和基于 Google TensorFlow 实现的模型。

| 实验（Experiment） | 准确率（Accuracy） |
|---|---|
| 使用 Dogs x Cats 数据集训练分类器 | 81.52% |
| 使用 DropOut 训练 | 82.36% |
| 使用数据增强训练 | 87.47% |

表 15.3：实验结果

就我们的目的而言，这里取得的结果在增强我们使用 C++ 和 Eigen 实现复杂计算机视觉分类器的能力方面是非常有意义的。

## 本章小结

本章介绍了一个实用的案例研究，其中使用 C++ 和 Eigen 从零开始开发了一个图像分类器。相对详细地讨论了在内存中加载和存储大型图像数据集的挑战，引入了使用异步 IO 预加载数据切片，以持续喂养训练算法。该图像分类器使用受 VGG 16 架构启发的网络，通过 Dogs x Cats 数据集进行训练。

尽管首次尝试就达到了报告的当前最优性能，但结果受到过拟合的强烈影响。因此，使用了两种正则化技术——DropOut 和数据增强——来减小过拟合的影响，最终验证准确率超过 87%。

像往常一样，我们会问是否能做得比这更好。答案是肯定的。然而，要取得更高的性能，我们需要增加模型容量并复用一些先前训练好的权重，这种技术称为迁移学习，将在下一章中介绍。

## 练习

1. 在案例研究中，我们使用了两种正则化方法：DropOut 和数据增强。修改示例以加入 L1 或 L2 正则化。

2. 重复实验，将 Adam 优化器替换为 RMSProp 或 Momentum。

3. 默认情况下，训练使用一个大小为 3 的循环缓冲区：

```
void run_experiment(const std::string &datapath, MODEL &model,
 Device &device, ..., const int batch_buffer_size = 3)
```

分析将 batch_buffer_size 改为 1 时对训练速度的影响。

## 参考文献

[1] Duda, Stork, and Hart, Pattern Classification, Wiley, 2000.

[2] Witten, Frank, and Hall, Data Mining, Practical Machine Learning Tools and Techniques, 2011, Morgan Kaufmann.

[3] Cybenko, Approximation by superpositions of a sigmoidal function, 1989.

[4] Dogs vs Cats, available at **https://www.kaggle.com/c/dogs-vs-cats**

[5] Jason Brownlee, How to Classify Photos of Dogs and Cats (with 97% accuracy), available at **https://machinelearningmastery.com/how-to-develop-a-convolutional-neural-network-to-classify-photos-of-dogs-and-cats/**

[6] Philippe Golle, Machine Learning Attacks Against the Asirra CAPTCHA, 2013.

[7] Edsger Dijkstra; WD123 Cooperating sequential processes, 1965.

[8] Circular Buffers, available at **https://www.kernel.org/doc/Documentation/circular-buffers.txt**

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者的交流环节：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 16 章　利用迁移学习提升训练性能

## 引言

迁移学习（transfer learning）是深度学习中一项引人注目的进展。它由复用模型来构建一个执行不同任务的新模型所构成。在实践中，它通过允许我们复用预训练模型，从而简化了新模型的开发，降低了从零开始构建模型所需的时间和代价。本章通过实际示例来介绍这一技术。

## 本章结构

本章涵盖的主题顺序如下：

- 迁移学习简介
- 加载与存储模型
- 复用 Dogs x Cats 数据集上训练的模型
- 使用 VGG16 与 ImageNet

## 学习目标

本章介绍使用迁移学习来开发新模型的方法。通过阅读本章，读者将了解从磁盘加载预训练模型的细节，并使用该模型来构建一个新的、不同的模型。仅使用 C++ 与 Eigen，读者将学习如何加载在 ImageNet 数据集上预训练的 VGG16 网络，从而快速开发新的强大系统。

## 迁移学习简介

令我们惊叹的是，深度学习经过数十年研究所琢磨出来的某些技术与概念，竟与生物系统中的对应行为如此相近。在本章中，我们将讨论这一观察的又一个真实例证。

设想一下，经过一段时间的训练后，你学会了一项新任务，比如演奏乐器或说一门外语。掌握这项新能力的过程，很可能需要学习许多截然不同的显式与隐式技能，其中一些甚至发生在肌肉层面。随后，你开始学习一项新的相关任务。尽管你在这项新任务上尚未达到相同的熟练程度，但你会感觉到学习过程比第一项任务容易得多。

事情是这样的：我们的大脑在某种程度上具备将一组任务中所获得的知识复用到另一组任务上的能力，从而提升我们在尚未积累经验的任务上的表现。这一过程与机器学习模型中的知识传递极为相似，正如本节所讨论的。

迁移学习是一种建模技术，它由复用先前训练好的模型来执行新任务所构成 [1]。

这一技术的应用十分多样。例如，可以复用分类器去执行不同的任务，比如回归甚至是无人监督的学习任务。再举一例，可以复用通过强化学习训练得到的模型，来构建一个新的模型以转录输入序列。由于模型本质上表示的是概率分布，因此将某个模型的知识复用到另一模型之中没有任何限制。

### 深度学习中迁移学习的常见用法

在大多数情况下，迁移学习的使用依赖于以下一个或多个场景 [2]：

- 复用预训练网络的特征提取部分来构建新模型。预训练网络的头部（head）被替换为将从零开始训练的新头部。
- 随后使用新数据集对整个模型进行训练。很多时候，新模型的预训练部分不会被重新训练。只有新的头部会被新训练所调整。因此，预训练部分被*冻结*（frozen），也就是说，它的权重不再被修改/训练。
- 有时，会解冻预训练部分顶部的少数几层，以允许对高阶特征表示进行*微调*（fine-tuning）。

复用模型要求它们在多次执行之间以某种方式被持久化保存。下一节将介绍如何使用原生 C++ 17 函数来存储与加载模型。

## 加载与存储模型

在考虑存储模型时，有两个主要关注点：

- 存储模型架构
- 存储模型参数

在本节中，我们仅处理存储权重与卷积核以便后续使用的问题。

### 存储层的权重

本质上，权重与卷积核都是浮点数的网格。因此，存储它们依赖于与使用持久化容器的浮点数序列化相同的若干问题。事实上，以二进制格式持久化一个数通常是有问题的，原因在于字节序（endianness）[3] 表示并非每个操作系统所通用的标准。如果文件是以小端（little-endian）方式写入的，而系统采用大端（big-endian）表示，那么它识别出的数值将不同，反之亦然。

> **注：** 在计算机中，字节序指的是一个数字的最高有效字节被存储的顺序。

此外，用于表示浮点数的位数并没有标准化，这引入了另一个问题来源。

应对这些问题的一种变通办法是将数字以文本形式存储。请看 `save_tensor_to_file()` 函数的如下实现：

```
using TYPE = float;

template <int _RANK>
void save_tensor_to_file(const Tensor<_RANK> &tensor, const std::string& file_path, bool as_row_major) {
std::ofstream file;
file.open(file_path, std::ios::out | std::ios::trunc);
if (!file.is_open()) {throw std::invalid_argument("Can't open " + file_path);}

const TYPE * data = tensor.data();
Eigen::Tensor<TYPE, _RANK, Eigen::RowMajor> tensor_rm;

if (as_row_major) {
Eigen::array<Eigen::Index, _RANK> suffle_dims;
for (int i = 0; i < _RANK; ++i) {
suffle_dims[i] = _RANK - i - 1;
}
tensor_rm = Eigen::TensorLayoutSwapOp<Eigen::Tensor<TYPE, _RANK, Eigen::ColMajor>>(tensor).shuffle(suffle_dims);
data = tensor_rm.data();
}

const int size = tensor.size();
for (int i = 0; i < size; ++i) {
file << data[i];
file << "\n";
}
file.close();
}
```

张量是网格对象，但在内部，它们是以连续线性存储的方式在内存中实现的。由于文件同样是线性流，我们的工作本质上就是把张量存储直接流式写入文件，并包含换行符以界定每一个数字。

一个棘手的细节是，Eigen 默认使用列主序（column-major）。因此，在多数情况下，使用列主序来存储与加载数据都能正常工作。不过，我们提供了一个以行主序（row major）输出数据的选项。如果你打算使用采用行主序存储模式的其他库来加载数据，这会很有帮助。

现在，加载数据可以通过如下函数以直接的方式进行：

```
template <int _RANK>
void load_tensor_from_file(Tensor<_RANK> &tensor, const std::string& file_path, bool as_row_major = true) {

std::ifstream file;
file.open(file_path);

if (!file) {throw std::invalid_argument("Can't open " + file_path);}

std::vector<TYPE> vec;
vec.reserve(tensor.size());

TYPE val;
for(std::string line; std::getline(file, line); ) {
std::istringstream in(line);
in >> val;
vec.push_back(val);
}

if (vec.size() != tensor.size()) {throw std::invalid_argument("Illegal number of lines " + std::to_string(vec.size()));}

auto dimensions = tensor.dimensions();
if (as_row_major) {
Eigen::array<Eigen::Index, _RANK> suffle_dims;
for (int i = 0; i < _RANK; ++i) {
suffle_dims[i] = _RANK - i - 1;
}
auto mapped = Eigen::TensorMap<Eigen::Tensor<TYPE, _RANK, Eigen::RowMajor>>(&vec[0], dimensions);
tensor = Eigen::TensorLayoutSwapOp<Eigen::Tensor<TYPE, _RANK, Eigen::RowMajor>>(mapped).shuffle(suffle_dims);
} else {
tensor = Eigen::TensorMap<Eigen::Tensor<TYPE, _RANK>>(&vec[0], dimensions);
}

file.close();
}
```

这里没什么好多说的。我们使用 `std::istringstream` 将文件中的数据作为浮点数读取，并在必要时将数据流从行主序转换为列主序。

由于训练一个模型需要耗费相当多的时间，找到一种方法来存储并取回其参数确实非常有用。在接下来的几节中，我们将看到使用这些过程的示例。

## 复用 Dogs x Cats 数据集上训练的模型

在上一章中，我们开发了一个将图像分类为两类——狗与猫——的模型。在本节中，我们将使用这同一个模型来构建一个分类器，把花的图像归入五个类别之一：雏菊（daisy）、蒲公英（dandelion）、玫瑰（roses）、向日葵（sunflowers）与郁金香（tulips）。当我们说"同一个模型"时，指的是同一组权重。也就是说，我们将使用通过 Dogs x Cats 数据集训练模型所得到的同一组权重，来搭建一个对来自 TF flowers 数据集 [4] 的花朵进行分类的模型。请参考下图：

![](images/Figure_16.1.png)

**图 16.1：TF flowers 中雏菊类别的一些样本**

> **注：** 你可以在本书的 GitHub 仓库中找到从 TensorFlow 官网下载 TF flowers 数据集的说明。

乍看之下，狗与猫的图像与花卉图像之间并不共享任何明显的语义特征。那么，复用那些权重真的有用吗？我们将在第一个实验中尝试回答这个问题。

### 使用 TF flowers 数据集训练模型

在复用 Dogs x Cats 模型的权重之前，我们先来看看用 TF flowers 数据集从零开始训练一个模型会得到怎样的结果。为此，我们定义如下模型：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int x_width = IMG_SIZE;
const int x_height = IMG_SIZE;

const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 128;
const int num_classes = 5;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
glorot_uniform_initializer(rng, kernels_0);
this->conv2d_0 = new Conv2DLayer
(device, kernels_0, new ReLU<DEVICE, 4>(device),
 std::vector<int>{1, 1, 1, 1});
this->conv2d_0->set_optimizer(Adam<4>());

this->maxpooling_0 = new MaxPooling(device, 2);

Tensor_4D kernels_1
(kernel_size, kernel_size, kernels_0.dimension(3), 32);
glorot_uniform_initializer(rng, kernels_1);
this->conv2d_1 = new Conv2DLayer
(device, kernels_1, new ReLU<DEVICE, 4>(device), 
std::vector<int>{1, 1, 1, 1});
this->conv2d_1->set_optimizer(Adam<4>());

this->maxpooling_1 = new MaxPooling(device, 2);

Tensor_4D kernels_2
(kernel_size, kernel_size, kernels_1.dimension(3), 64);
glorot_uniform_initializer(rng, kernels_2);
this->conv2d_2 = new Conv2DLayer
(device, kernels_2, new ReLU<DEVICE, 4>(device), 
std::vector<int>{1, 1, 1, 1});
this->conv2d_2->set_optimizer(Adam<4>());

this->maxpooling_2 = new MaxPooling(device, 2);

this->flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * 
reduced_image_size * kernels_2.dimension(3);

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
this->dense = new DenseLayer(device, W1, new ReLU<DEVICE, 
2>(device));
this->dense->set_optimizer(Adam<2>());

Tensor_2D W2(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, W2);
this->output_layer = new SoftmaxCrossEntropyLayer(device, W2);
this->output_layer->set_optimizer(Adam<2>());
}

private:
const int IMG_SIZE;
Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DenseLayer<DEVICE> *output_layer;

};
```

你可能已经注意到，这个模型与上一章所用的模型非常相似。事实上，这里唯一的区别在于输出神经元的数量（五个，以匹配五种花卉的类别数）以及使用了更小的密集层（dense layer）：

```
const int hidden_neurons = 128;
const int num_classes = 5;
```

现在，使用与上一章相同的增强过程再次训练这个模型，得到如下输出：

![](images/Figure_16.2.png)

**图 16.2：用 TF flowers 数据集从零开始训练模型**

> **注：** 由于参数的随机化与数据增强，该程序每次运行都会输出略有差异的结果。

在本例中，使用数据增强从零开始训练模型，最高达到了 71.84% 的准确率。我们将以这一结果作为基线，来与接下来使用迁移学习的模型的表现进行比较。

### 复用 Dogs x Cats 模型的权重

为了复用由 Dogs x Cats 模型训练得到的权重，我们需要把这些模型权重存储到持久化存储（如文件）中。为此，我们将在模型类中加入一个新方法来存储模型权重：

```
void save(const std::string &folder, bool override, bool as_rowmajor) const {

bool fail = fs::exists(folder);
if (fail) {
if (override) {
fail = fs::remove_all(folder) == 0;
} else {
std::cerr << folder << " already exists. Use override = true to override.\n";
}
}

fail = fail || !fs::create_directory(folder);

if (!fail) {
fs::path dir(folder);

save_tensor_to_file(this->conv2d_0->get_kernels(), (dir / fs::path("conv2d_0.txt")).string(), as_rowmajor);
save_tensor_to_file(this->conv2d_1->get_kernels(), (dir / fs::path("conv2d_1.txt")).string(), as_rowmajor);
save_tensor_to_file(this->conv2d_2->get_kernels(), (dir / fs::path("conv2d_2.txt")).string(), as_rowmajor);
save_tensor_to_file(this->dense->get_weight(), (dir / fs::path("dense.txt")).string(), as_rowmajor);
save_tensor_to_file(this->output_layer->get_weight(), (dir / fs::path("output_layer.txt")).string(), as_rowmajor);
}
}
```

现在，我们可以在每轮训练之后调用这个方法：

```
model.save("models/dogs_cats_augmentation/" + std::to_string(start_ts) + "/" + std::to_string(epoch) + "/", true, true);
```

这样，每一轮都会生成一堆文本文件，如下图所示：

![](images/Figure_16.3.png)

**图 16.3：Dogs x Cats 模型持久化后的权重**

现在，我们在初始化其他模型时可以预先加载这些权重。请看如下模型：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int x_width = IMG_SIZE;
const int x_height = IMG_SIZE;

const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 128;
const int num_classes = NUMBER_CLASSES;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
load_tensor_from_file(kernels_0, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_0.txt");
this->conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});
this->conv2d_0->set_optimizer(Adam<4>());

this->maxpooling_0 = new MaxPooling(device, 2);

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
load_tensor_from_file(kernels_1, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_1.txt");
this->conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});
this->conv2d_1->set_optimizer(Adam<4>());

this->maxpooling_1 = new MaxPooling(device, 2);

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
load_tensor_from_file(kernels_2, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_2.txt");
this->conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});
this->conv2d_2->set_optimizer(Adam<4>());

this->maxpooling_2 = new MaxPooling(device, 2);

this->flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * reduced_image_size * kernels_2.dimension(3);

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
this->dense = new DenseLayer(device, W1, new ReLU<DEVICE, 2>(device));
this->dense->set_optimizer(Adam<2>());

Tensor_2D W2(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, W2);
this->output_layer = new SoftmaxCrossEntropyLayer(device, W2);
this->output_layer->set_optimizer(Adam<2>());
}

private:
const int IMG_SIZE;
Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DenseLayer<DEVICE> *output_layer;
};
```

这个模型与我们之前用于花卉数据集训练的模型完全相同。这里唯一的区别是使用了先前从 Dogs x Cats 模型训练得到的模型：

```
Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
load_tensor_from_file(kernels_0, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_0.txt");
this->conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
load_tensor_from_file(kernels_1, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_1.txt");
this->conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
load_tensor_from_file(kernels_2, "models/dogs_cats_augmentation/runs/87.27/39/conv2d_2.txt");
this->conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<DEVICE, 4>(device), std::vector<int>{1, 1, 1, 1});
this->conv2d_2->set_optimizer(Adam<4>());
```

注意，我们只复用了卷积核。Dogs x Cats 模型的密集层与输出层尺寸不同。因此，我们无法用它们来为我们的花卉数据集模型进行初始化。

现在，我们可以像往常一样训练这个模型：

![](images/Figure_16.4.png)

**图 16.4：复用 Dogs x Cats 权重来训练 TF flowers**

结果相当可靠。该模型达到了 77.38% 的准确率，比同一数据集上先前的模型高出 5.5 个百分点。

现在，我们可以回到那个问题：*复用狗与猫模型的权重来给花朵分类，真的有用吗？* 答案是肯定的，上面的结果显示复用权重是值得的。但为什么呢？狗、猫与花朵之间有什么共同点？既无共同点，又一切共有。尽管与花朵相比，狗和猫在语义上是截然不同的对象，但它们的图像共享大量低级特征，比如分割模式、光照、阴影与纹理，这些都是其图像的基石，无论它们是狗、猫、花、人还是别的什么。

我们在*第 9 章"编写梯度下降算法"*中讨论过这些要点，当时我们了解到可以使用梯度下降来自动提取用于检测图像边缘的滤波器。事实上，边缘只是模型用来从图像中提取更复杂模式的众多特征类型之一。特别是，由于权重共享，卷积擅长捕捉这些特征。正因如此，CNN 中仅由卷积与池化组成的最初几段，通常被称为特征提取。

## 使用 VGG16 与 ImageNet

在上一章中，我们讨论了 VGG 网络 [5] 在开发深度学习模型中的重要意义。我们已经看到，VGG16 是一种特定的卷积神经网络，拥有 16 个可训练层、13 个卷积层以及 3 个全连接层。请参考下图：

![](images/Figure_16.5.png)

**图 16.5：VGG16 结构示意图**

尽管 VGG16 并非 ILSVRC-2014 [6] 的冠军，但它在该竞赛中取得了名列前茅的表现，仅以微弱差距输给 Google LeNet 而未能夺冠。尽管如此，VGG 通过使用小卷积核与非常深的网络，确立了——迄今仍是——全新的卷积网络架构范式。这一架构已被证明在广泛的场景与应用中行之有效。

下表描述了 VGG16 中每一列的维度。请注意，参数数量未计入偏置。

|  | Layer | Input | Output | # parameters |
|---|---|---|---|---|
| 1 | block 1 conv 1 | 224x224x3 | 224x224x64 | 1,728 |
| 2 | block 1 conv 2 | 224x224x64 | 224x224x64 | 36,864 |
|  | block 1 max pool | 224x224x64 | 112x112x64 | 0 |
| 3 | block 2 conv 1 | 112x112x64 | 112x112x128 | 73,728 |
| 4 | block 2 conv 2 | 112x112x128 | 112x112x128 | 147,456 |
|  | block 2 max pool | 112x112x128 | 56x56x128 | 0 |
| 5 | block 3 conv 1 | 56x56x128 | 56x56x256 | 294,912 |
| 6 | block 3 conv 2 | 56x56x256 | 56x56x256 | 589,824 |
| 7 | block 3 conv 3 | 56x56x256 | 56x56x256 | 589,824 |
|  | block 3 max pool | 56x56x256 | 28x28x256 | 0 |
| 8 | block 4 conv 1 | 28x28x256 | 28x28x512 | 1,179,648 |
| 9 | block 4 conv 2 | 28x28x512 | 28x28x512 | 2,359,296 |
| 10 | block 4 conv 3 | 28x28x512 | 28x28x512 | 2,359,296 |
|  | block 4 max pool | 28x28x512 | 14x14x512 | 0 |
| 11 | block 5 conv 1 | 14x14x512 | 14x14x512 | 2,359,296 |
| 12 | block 5 conv 2 | 14x14x512 | 14x14x512 | 2,359,296 |
| 13 | block 5 conv 3 | 14x14x512 | 14x14x512 | 2,359,296 |
|  | block 5 max pool | 14x14x512 | 7x7x512 | 0 |
| 14 | dense 1 | 25,088 | 4,096 | 102,760,448 |
| 15 | dense 2 | 4,096 | 4,096 | 16,777,216 |
| 16 | softmax | 4,096 | 1,000 | 4,096,000 |
| Total of parameters (not counting bias): | 138,344,128 |

**表 16.1：VGG16 维度**

使用预训练 VGG 网络开发新模型的典型场景是：复用网络的前半部分，即特征提取器，并用由两到三个密集、全连接层组成的序列替换头部（head）。人们常以这种方式，配合预训练的 ImageNet 权重使用 VGG 来构建执行分类或回归等任务的新模型。下一节将举例说明这一场景。

### 定义基于 VGG16 的模型

如下模型实现了一个 VGG16 特征提取器，后接两个全连接层：

```
template <typename DEVICE, typename GEN>
class Model {

public:
// ...
private:
const int IMG_SIZE;

// VGG16 特征提取器

Conv2DLayer<DEVICE> *block1_conv1;
Conv2DLayer<DEVICE> *block1_conv2;
MaxPooling<DEVICE> *block1_pool;

Conv2DLayer<DEVICE> *block2_conv1;
Conv2DLayer<DEVICE> *block2_conv2;
MaxPooling<DEVICE> *block2_pool;

Conv2DLayer<DEVICE> *block3_conv1;
Conv2DLayer<DEVICE> *block3_conv2;
Conv2DLayer<DEVICE> *block3_conv3;
MaxPooling<DEVICE> *block3_pool;

Conv2DLayer<DEVICE> *block4_conv1;
Conv2DLayer<DEVICE> *block4_conv2;
Conv2DLayer<DEVICE> *block4_conv3;
MaxPooling<DEVICE> *block4_pool;

Conv2DLayer<DEVICE> *block5_conv1;
Conv2DLayer<DEVICE> *block5_conv2;
Conv2DLayer<DEVICE> *block5_conv3;
MaxPooling<DEVICE> *block5_pool;

// 网络顶端 / 头部

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DenseLayer<DEVICE> *output_layer;

};
```

该模型的构造函数定义如下：

```
Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int kernel_size = 3;
const int hidden_neurons = 128;
const int num_classes = 2;

Tensor_4D blk1_c1_knl(kernel_size, kernel_size, 3, 64);
load_tensor_from_file(blk1_c1_knl, "data/vgg16/imagenet/blk1_c1_knl.txt");
this->block1_conv1 = new Conv2DLayer(device, blk1_c1_knl, new ReLU<4>());

Tensor_4D blk1_c2_knl(kernel_size, kernel_size, 64, 64);
load_tensor_from_file(blk1_c2_knl, "data/vgg16/imagenet/blk1_c2_knl.txt");
this->block1_conv2 = new Conv2DLayer(device, blk1_c2_knl, new ReLU<4>());

this->block1_pool = new MaxPooling(device, 2);

Tensor_4D blk2_c1_knl(kernel_size, kernel_size, 64, 128);
load_tensor_from_file(blk2_c1_knl, "data/vgg16/imagenet/blk2_c1_knl.txt");
this->block2_conv1 = new Conv2DLayer(device, blk2_c1_knl, new ReLU<4>());

Tensor_4D blk2_c2_knl(kernel_size, kernel_size, 128, 128);
load_tensor_from_file(blk2_c2_knl, "data/vgg16/imagenet/blk2_c2_knl.txt");
this->block2_conv2 = new Conv2DLayer(device, blk2_c2_knl, new ReLU<4>());

this->block2_pool = new MaxPooling(device, 2);

Tensor_4D blk3_c1_knl(kernel_size, kernel_size, 128, 256);
load_tensor_from_file(blk3_c1_knl, "data/vgg16/imagenet/blk3_c1_knl.txt");
this->block3_conv1 = new Conv2DLayer(device, blk3_c1_knl, new ReLU<4>());

Tensor_4D blk3_c2_knl(kernel_size, kernel_size, 256, 256);
load_tensor_from_file(blk3_c2_knl, "data/vgg16/imagenet/blk3_c2_knl.txt");
this->block3_conv2 = new Conv2DLayer(device, blk3_c2_knl, new ReLU<4>());

Tensor_4D blk3_c3_knl(kernel_size, kernel_size, 256, 256);
load_tensor_from_file(blk3_c3_knl, "data/vgg16/imagenet/blk3_c3_knl.txt");
this->block3_conv3 = new Conv2DLayer(device, blk3_c3_knl, new ReLU<4>());

this->block3_pool = new MaxPooling(device, 2);

Tensor_4D blk4_c1_knl(kernel_size, kernel_size, 256, 512);
load_tensor_from_file(blk4_c1_knl, "data/vgg16/imagenet/blk4_c1_knl.txt");
this->block4_conv1 = new Conv2DLayer(device, blk4_c1_knl, new ReLU<4>());

Tensor_4D blk4_c2_knl(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(blk4_c2_knl, "data/vgg16/imagenet/blk4_c2_knl.txt");
this->block4_conv2 = new Conv2DLayer(device, blk4_c2_knl, new ReLU<4>());

Tensor_4D blk4_c3_knl(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(blk4_c3_knl, "data/vgg16/imagenet/blk4_c3_knl.txt");
this->block4_conv3 = new Conv2DLayer(device, blk4_c3_knl, new ReLU<4>());

this->block4_pool = new MaxPooling(device, 2);

Tensor_4D blk5_c1_knl(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(blk5_c1_knl, "data/vgg16/imagenet/blk5_c1_knl.txt");
this->block5_conv1 = new Conv2DLayer(device, blk5_c1_knl, new ReLU<4>());

Tensor_4D blk5_c2_knl(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(blk5_c2_knl, "data/vgg16/imagenet/blk5_c2_knl.txt");
this->block5_conv2 = new Conv2DLayer(device, blk5_c2_knl, new ReLU<4>());

Tensor_4D blk5_c3_knl(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(blk5_c3_knl, "data/vgg16/imagenet/blk5_c3_knl.txt");
this->block5_conv3 = new Conv2DLayer(device, blk5_c3_knl, new ReLU<4>());

this->block5_pool = new MaxPooling(device, 2);

this->flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 32;

const int flatten_size = reduced_image_size * reduced_image_size * 512;

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
this->dense = new DenseLayer(device, W1, new ReLU<2>());
this->dense->set_optimizer(Adam<2>());

Tensor_2D W2(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, W2);
this->output_layer = new SoftmaxCrossEntropyLayer(device, W2);
this->output_layer->set_optimizer(Adam<2>());
}
```

我们使用 `load_tensor_from_file(...)` 工具函数，用存储在 "data/vgg16/imagenet/" 文件夹中的权重文件预先加载特征提取卷积核。

> **注：** 请在 GitHub 上查看本书仓库，以获取下载这些文件的说明。

网络顶端的密集层权重，像往常一样使用 Glorot（或 He）均匀初始化进行随机初始化。我们不会再训练卷积层的权重。因此，我们可以将 `forward()` 与 `backward()` 过程定义如下：

```
void forward(const Tensor_4D &input) {

this->block1_conv1->forward(input);
this->block1_conv2->forward(this->block1_conv1->get_output());
this->block1_pool->forward(this->block1_conv2->get_output());

this->block2_conv1->forward(this->block1_pool->get_output());
this->block2_conv2->forward(this->block2_conv1->get_output());
this->block2_pool->forward(this->block2_conv2->get_output());

this->block3_conv1->forward(this->block2_pool->get_output());
this->block3_conv2->forward(this->block3_conv1->get_output());
this->block3_conv3->forward(this->block3_conv2->get_output());
this->block3_pool->forward(this->block3_conv3->get_output());

this->block4_conv1->forward(this->block3_pool->get_output());
this->block4_conv2->forward(this->block4_conv1->get_output());
this->block4_conv3->forward(this->block4_conv2->get_output());
this->block4_pool->forward(this->block4_conv3->get_output());

this->block5_conv1->forward(this->block4_pool->get_output());
this->block5_conv2->forward(this->block5_conv1->get_output());
this->block5_conv3->forward(this->block5_conv2->get_output());
this->block5_pool->forward(this->block5_conv3->get_output());

this->flatten->forward(this->block5_pool->get_output());
this->dense->forward(this->flatten->get_output());
this->output_layer->forward(this->dense->get_output());

}

void backward(const Tensor_2D &upstream) {
this->output_layer->backward(upstream, true);
this->dense->backward(this->output_layer->get_downstream(), false);
}
```

尽管我们像往常一样将输入在整个网络中前向传播，但反向传播只运行在最后两个密集层上，它们才是模型中仅有的可训练层。原因在于我们并不打算拟合模型中 VGG 段的卷积核——这些卷积核此前已在 ImageNet 上训练过。因此，对这些层调用任何 `backward()` 都只会浪费计算资源与时间。

> **注：** 在不更新一个或多个可训练参数的情况下训练模型的过程，通常被称为冻结（freezing）。

最后，我们需要更新模型。由于我们冻结了模型的特征提取器部分，在卷积层上调用 `update()` 毫无意义。因此，我们只在网络头部（head）的层上调用 `update()`：

```
void update(const TYPE learning_rate, int epoch) {
this->dense->update(learning_rate, epoch);
this->output_layer->update(learning_rate, epoch);
}
```

### ImageNet 预处理

在我们开始使用 ImageNet 预训练权重训练基于 VGG16 的模型之前，有一件事我们必须了解。ImageNet 权重通常以 BGR、零中心化的分布方式共享。这意味着这些权重是由经过如下预处理后的图像训练得到的：

- BGR 通道顺序（而非通常的 RGB 顺序）
- 每个通道通过从该通道中每个像素的值减去 ImageNet 数据集中该通道像素的均值来实现零中心化

这使我们的预处理函数如下所示：

```
void processing_image(cv::Mat &src, cv::Mat &dest) {
cv::Mat converted;
src.convertTo(converted, CV_32F);
dest = converted - cv::Scalar(103.939f, 116.779f, 123.68f);
}
```

其中 103.939、116.779 与 123.68 是 BGR 通道顺序下 ImageNet 的均值。

### 训练基于 VGG16 的模型

一旦我们定义了模型及其训练方式，我们终于可以进入网络训练这一步。在这里，我们可以使用相同的数据集，即 Dogs x Cats 数据集，以及和前面示例相同的超参数与设置：

```
int main(int, char **)
{

using DEVICE = Eigen::ThreadPoolDevice;
using GEN = std::mt19937;
using MODEL = Model<DEVICE, GEN>;

std::random_device rd{};
const auto seed = rd();
GEN rng(seed);
std::cout << "Using seed " << seed << "\n";

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
DEVICE device(&tp, threads);

const int IMAGE_SIZE = 224;

MODEL model(device, rng, IMAGE_SIZE);

run_experiment<DEVICE, GEN, MODEL, Data_Augmentation_ParallelBatches<GEN>>(
"data/dogs_x_cats/PetImages",
model, device, rng,
1, // 轮次
32, // 小批量大小
0.001, // 学习率
false // 是否将图像调整为正方形
);

std::cout << "success\n";

return 0;
}
```

事实上，这些设置几乎完全相同。请注意，我们将轮次数量设置为仅一个轮次。

像往常一样构建并运行这个程序，会得到类似如下的输出：

![](images/Figure_16.6.png)

**图 16.6：使用 Dogs x Cats 训练基于 VGG16 的模型**

这个结果部分令人惊讶，部分又在意料之中。仅在一个轮次内，该模型就达到了 97.8% 的验证准确率。考虑到 Dogs x Cats 数据集的质量问题，这样的表现相当惊人，远远超过了之前所有的模型。仅仅一个轮次。但这是怎么回事？为什么模型仅在一个轮次内就达到了如此高的表现？

正如所料，预训练的 ImageNet 权重提供了非常高的表现，即便它们并非专门训练用于区分狗与猫。结合 VGG16 架构，ImageNet 的参数能够提取出图像中更为本质的特征，网络头部仅需一个训练轮次就能学会如何依据这些特征来区分狗图像与猫图像。简而言之，所有艰苦的工作都是在之前 VGG16 于 ImageNet 数据集上的训练过程中完成的。

总之，一旦我们冻结了 VGG 权重，实际上只需一个轮次来拟合网络头部的两个密集层。这清楚地证明了迁移学习具备复用预训练模型来构建执行不同任务集的稳健新模型的能力。

## 本章小结

本章介绍了迁移学习这一强大而实用的工具，它通过复用一个或多个预训练模型来执行新任务，从而开发新模型。作为一个实际示例，我们学习了如何复用上一章引入的二分类器，来开发一个新的分类器，将花朵归入五种可能类别之一。

我们还学习了如何加载在 ImageNet 数据集上预训练的 VGG16 模型，以构建一个超越此前用 Dogs x Cats 数据集从零训练的模型表现的新模型。这些实验所表明的是，迁移学习是快速开发新的强大模型的一项必备工具。

在下一章中，我们将使用迁移学习来加速开发一个目标定位（object localization）系统，这是一个执行两种不同任务的模型：对目标类型进行分类，以及对目标坐标进行回归。

## 练习

1. 在本章中，我们展示了一个使用纯文本文件来序列化张量内容的函数。这种方法避免了与浮点数字节表示相关的可移植性问题。然而，使用文本表示来持久化浮点数也会引入其他问题。列举这些问题，并在适用时提出解决方案。
1. 修改加载与存储函数，使其在文件中同时存储张量的维度。为此，请在文件中定义一个包含张量维度信息的文件头。
1. 使用 TF flowers 数据集，通过迁移学习复用以 ImageNet 权重预训练的 VGG16 网络来训练一个模型。

## 参考文献

[1] Goodfellow, Bengio & Courville, Deep Learning, MIT Press, 2016.

[2] Transfer learning and fine-tuning, available at **https://www.tensorflow.org/tutorials/images/transfer_learning**

[3] How to write endian-independent code in C, available at **https://developer.ibm.com/articles/au-endianc/**

[4] tf_flowers, available at **https://www.tensorflow.org/datasets/catalog/tf_flowers**

[5] Very Deep Convolutional Networks for Large-Scale Image Recognition, available at **https://arxiv.org/abs/1409.1556**

[6] Large Scale Visual Recognition Challenge 2014 (ILSVRC2014), available at **https://www.image-net.org/challenges/LSVRC/2014/results.php**

加入本书的 Discord 空间

加入本书的 Discord 工作区，获取最新更新、优惠、全球技术动态、新版本发布以及与作者交流的会话：

**https://discord.bpbonline.com**

![](images/fm1.png)


# 第 17 章　开发目标定位系统

## 引言

本章介绍目标定位系统（object localization system）这一项目——它是一种特殊的混合深度学习模型，能够确定图像中物体的类别与坐标。我们将讨论这类系统的本质，并通过三个实验来学习如何从零开始训练一个目标定位系统：先从基础的回归入手，再把模型与分类器结合，得到一个双头的混合模型。

## 本章结构

本章涵盖的主题顺序如下：

- 本章中的实验
- 定义目标定位系统
- 实验 1：构建回归模型
- 实验 2：训练目标定位模型
- 使用 IoU 比较边界框预测
- 实验 3：使用迁移学习并微调

## 学习目标

本章通过实现一个混合模型，运用本书此前讨论过的技术与算法来在图像中查找并分类物体，从而展示目标定位系统的开发过程。读完本章，读者将理解仅使用 C++ 与 Eigen 开发一个真实而复杂的混合计算机视觉系统所面临的关键挑战。读者还将学习用于比较此类系统的标准评价指标，并通过复用预训练网络、应用迁移学习来提升模型性能。

## 本章中的实验

本章包含三个实验：

| ID | Description（描述） |
|---|---|
| Exp-17.1 | Building a regressor model（构建回归模型） |
| Exp-17.2 | Training the object localization model（训练目标定位模型） |
| Exp-17.3 | Using transfer learning to improve the model performance（使用迁移学习提升模型性能） |

表 17.1：本章实验列表

## 定义目标定位系统

生物的关键能力之一，是能够识别物体及其在视野中的位置。多年来，复现这种能力一直是深度学习领域最活跃的研究方向之一，并催生了目标定位系统等进展。

目标定位系统是一类特殊的混合模型，它结合了两项任务：定位物体的坐标，以及对物体的类别进行分类。请看下面的例子：

![](images/Figure_17.1.png)

**图 17.1：带有边界框标注的图像**

在上图中，我们给出了物体的坐标及其类别。坐标以边界框（bounding box）的形式给出。边界框是界定一个物体的最小矩形区域。在上面的例子中，每张图像都只有一个目标物体。当然，很多时候，一张图像中会描绘多个物体。请看下面的例子：

![](images/Figure_17.2.png)

**图 17.2：包含两个语义物体的图像示例**

一个目标定位模型一次只能处理图像中的一个物体。而能够识别同一张图像中多个物体的模型，则被专门称为目标检测器（object detector）。

> **注：** 为简单起见，本章只关注目标定位模型。

边界框是在二维图像空间上用四个数字定义的矩形。遗憾的是，这里并没有统一的标准。一些常见的配置如下：

- (x, y, w, h)：其中 (x, y) 是左上角点的坐标，w 表示矩形宽度，h 表示矩形高度。
- (xc, yc, wh, hh)：其中 (xc, yc) 是矩形中心，wh 是半宽，hh 是半高。
- (x1, y1, x2, y2)：(x1, y1) 是图像的左上角，(x2, y2) 是图像的右下角。

此外，这些坐标有时以像素给出，有时则归一化为 0 到 1 之间的值。

本质上，一个目标定位模型执行两项任务：

- 对物体进行分类
- 对四个边界框坐标进行回归

分类器在本书的理论与实践部分都已详细讲解过。然而，我们此前并未讨论过回归。下一个实验将阐明这一主题。

## 实验 1：构建回归模型

本实验介绍如何训练一个模型，利用回归来检测图像中单个物体的边界框。在讨论模型工程之前，我们先来谈谈回归。

分类器预测的是类别，而回归模型预测的是实数。回归模型的一个典型例子是：根据房屋的特征（如面积、房龄、地址、户型、配套设施等）来预测其售价的系统。作为该任务的基准，一个著名的数据集是《波士顿房价数据集》[1]（The Boston Housing Dataset）。

这类问题在机器学习的早期被深入研究，当时输入变量的数量必须很少。对于如此小的输入，多层感知机（multilayer perceptron）给出的结果还算有用且可以接受。

以数字图像作为输入来预测边界框的任务，超出了多层感知机的实际能力上限，需要像我们熟知的卷积网络这样更先进的模型。请看下面的例子：

![](images/Figure_17.3.png)

**图 17.3：用于边界框预测的第一个回归模型**

我们将使用这个模型进行边界框回归。它可以如下实现：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {

const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 512;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
glorot_uniform_initializer(rng, kernels_0);
conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<4>());

maxpooling_0 = new MaxPooling(device, 2);

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
glorot_uniform_initializer(rng, kernels_1);
conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<4>());

maxpooling_1 = new MaxPooling(device, 2);

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
glorot_uniform_initializer(rng, kernels_2);
conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<4>());

maxpooling_2 = new MaxPooling(device, 2);

flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * reduced_image_size * kernels_2.dimension(3);

Tensor_2D WD(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, WD);
dense = new DenseLayer(device, WD, new ReLU<2>());

dropout = new DropoutLayer<DEVICE, 2, GEN>(device, 0.5, rng);

Tensor_2D WR(hidden_neurons, 4);
glorot_uniform_initializer(rng, WR);
regressor_head = new DenseLayer(device, WR, new Sigmoid<2>());

}

private:

Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DropoutLayer<DEVICE, 2, GEN> *dropout;

DenseLayer<DEVICE> *regressor_head;

};
```

让我们深入模型的细节。

### 输出层

与分类器不同，回归模型不使用 softmax 层作为输出。请记住，softmax 模拟的是离散的概率分布。例如，softmax 的输出之和必须为 1。当然，这一限制对图像中物体的边界框坐标并不适用。因此，使用逐元素（coefficient-wise）激活函数（如 linear、sigmoid，甚至 ReLU）来定义输出层会更加方便：

```
Tensor_2D WR(hidden_neurons, 4);
glorot_uniform_initializer(rng, WR);
regressor_head = new DenseLayer(device, WR, new Sigmoid<2>());
regressor_head->set_optimizer(Adam<2>());
```

### 反向步骤

类似地，交叉熵（cross-entropy）代价函数在分类问题上更易处理。一般来说，不同类别之间并不存在数值上的关系。而在回归中，输出是数值，这使我们能够使用那些可以利用这种数值关系的代价函数。

由于其简单和快速，均方误差（MSE）是回归问题中最常用的代价函数：

![](images/1.jpg)

其中 *TRUE* 是真实标注（ground truth），*PRED* 是模型预测，*N* 是 *TRUE* 的大小。

> **注：** MSE 在第 6 章《通过最小化代价函数学习》中已介绍。

我们可以在回归模型的反向步骤（backward step）中使用 MSE，如下所示：

```
void backward(const Tensor_2D &TRUE) {

MSE mse_fn;
auto PRED = regressor_head.get_output();
auto upstream_gradient = mse_fn.derivative(TRUE, PRED);

regressor_head->backward(upstream_gradient, true);

dropout->backward(regressor_head->get_downstream(), true);

dense->backward(dropout->get_downstream(), true);
flatten->backward(dense->get_downstream(), true);

maxpooling_2->backward(flatten->get_downstream(), true);
conv2d_2->backward(maxpooling_2->get_downstream(), true);

maxpooling_1->backward(conv2d_2->get_downstream(), true);
conv2d_1->backward(maxpooling_1->get_downstream(), true);

maxpooling_0->backward(conv2d_1->get_downstream(), true);
conv2d_0->backward(maxpooling_0->get_downstream(), false);

}
```

### 加载边界框数据

用于训练模型的数据由四元组 (Xmin, Ymin, Xmax, Ymax) 组成：

![](images/Figure_17.4.png)

**图 17.4：本章使用的坐标系**

每张图像的标注数据必须以批量的形式喂给模型，如下所示：

```
for (int i = 0; i < batch_size; ++i) {
int instance = instance_indexes[begin + i];

const std::string &path = (*data)(instance, 0);
cv::Mat src = cv::imread(path, cv::IMREAD_COLOR);
if (src.empty()) {
throw std::invalid_argument(path + " is not a valid image.");
}

int width = std::stoi((*data)(instance, 2));
int height = std::stoi((*data)(instance, 3));
int xmin = std::stoi((*data)(instance, 4));
int ymin = std::stoi((*data)(instance, 5));
int xmax = std::stoi((*data)(instance, 6));
int ymax = std::stoi((*data)(instance, 7));

cv::Mat processed_image, squared;

if (center_images) {
make_image_square(src, squared, xmin, ymin, xmax, ymax);
int max_side = std::max(width, height);
width = max_side;
height = max_side;
} else {
squared = src;
}

processing_image(squared, processed_image, xmin, ymin, xmax, ymax);

convert_to_tensor(processed_image, tensor, scale);
batch.X.chip<0>(i) = tensor;

batch.B(i, 0) = std::max(TYPE(0.), static_cast<TYPE>(xmin) / width);
batch.B(i, 1) = std::max(TYPE(0.), static_cast<TYPE>(ymin) / height);
batch.B(i, 2) = std::min(TYPE(1.), static_cast<TYPE>(xmax) / width);
batch.B(i, 3) = std::min(TYPE(1.), static_cast<TYPE>(ymax) / height);

}
```

> **注：** 由于数据增强，我们必须注意并确保 Xmin、Ymin、Xmax、Ymax 落在 [0..1] 区间内。

模型中其余的部分与此前各章描述的分类模型十分相似。

### 训练回归模型

一旦完成模型的定义，我们终于可以开始训练模型了。为此，我们需要一个带有边界框标注的数据集。由于此前使用过的数据集都没有这类标注，我们必须为这项任务找一个新数据集。Oxford Pets III [2] 就是提供边界框标注数据的一个例子。我们稍后会更详细地介绍这个数据集。

> **注：** 下载 Oxford Pets 数据集的说明可在本书的在线仓库中找到。

我们可以使用以下广为人知的代码来启动新模型的训练：

```
int main(int, char **)
{

using DEVICE = Eigen::ThreadPoolDevice;
using GEN = std::mt19937;
using MODEL = Model<DEVICE, GEN>;

std::random_device rd{};
const auto seed = rd();
GEN rng(seed);

const int threads = std::thread::hardware_concurrency();
Eigen::ThreadPool tp(threads);
DEVICE device(&tp, threads);

const int IMAGE_SIZE = 224;

MODEL model(device, rng, IMAGE_SIZE);

run_experiment<DEVICE, GEN, MODEL, Data_Augmentation_ParallelBatches<GEN>>(
"../../data/Oxford-IIIT_Pet_Dataset",
model, device, rng,
40, // 轮次
16, // 小批量大小
0.001, // 学习率
false // 是否将图像变为正方形
);
std::cout << "success\n";
return 0;
}
```

该程序产生如下输出：

![](images/Figure_17.5.png)

**图 17.5：训练回归模型**

由于这是我们第一次尝试训练这个模型，有人可能会想知道这些结果有多好。检查训练效果的一个简单方法，是用模型对取自验证数据的一些图像预测边界框：

![](images/Figure_17.6.png)

**图 17.6：第一个回归模型的边界框**

> **注：** 绿色边界框表示真实标注，蓝色矩形表示预测边界框。

值得注意的是，真实标注与预测边界框之间的差异提示了某种质量评价指标。这个想法将在后续某个小节介绍 IoU 指标时进一步展开。

既然我们已经知道了如何训练回归模型，接下来就该把回归器和分类器组合进同一个网络，构建目标定位模型了。

## 实验 2：训练目标定位模型

本实验的任务是构建一个目标定位系统——一个同时执行分类与回归任务的模型。

一种粗暴地把两个模型结合起来的方式，是构建两个独立的模型，然后分别调用它们，把相同的输入传给二者。当然，以这种方式搭建目标定位系统会浪费资源、训练时间、内存，并造成重复计算。*我们能否做得更好？* *当然可以*。

在更好的方案里，我们把两个模型合并为一个，如下图所示：

![](images/Figure_17.7.png)

**图 17.7：实现一个目标定位系统的双头网络**

本书此前介绍的模型多少是线性的，只有一个输入和一个输出。然而，上面的模型有一个输入，却有两个输出。*我们该如何连接这样的模型？* 请看以下实现：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {

const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 512;
const int num_classes = NUMBER_CLASSES;

Tensor_4D kernels_0(kernel_size, kernel_size, channels, 16);
glorot_uniform_initializer(rng, kernels_0);
conv2d_0 = new Conv2DLayer(device, kernels_0, new ReLU<4>());

maxpooling_0 = new MaxPooling(device, 2);

Tensor_4D kernels_1(kernel_size, kernel_size, kernels_0.dimension(3), 32);
glorot_uniform_initializer(rng, kernels_1);
conv2d_1 = new Conv2DLayer(device, kernels_1, new ReLU<4>());

maxpooling_1 = new MaxPooling(device, 2);

Tensor_4D kernels_2(kernel_size, kernel_size, kernels_1.dimension(3), 64);
glorot_uniform_initializer(rng, kernels_2);
conv2d_2 = new Conv2DLayer(device, kernels_2, new ReLU<4>());

maxpooling_2 = new MaxPooling(device, 2);

flatten = new FlattenLayer<DEVICE, 4>(device);

int reduced_image_size = IMG_SIZE / 8;

const int flatten_size = reduced_image_size * reduced_image_size * kernels_2.dimension(3);

Tensor_2D W1(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, W1);
dense = new DenseLayer(device, W1, new ReLU<2>());
dense->set_optimizer(Adam<2>());

dropout = new DropoutLayer<DEVICE, 2, GEN>(device, 0.5, rng);

Tensor_2D WC(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, WC);
classifier_head = new SoftmaxCrossEntropyLayer(device, WC);
classifier_head->set_optimizer(Adam<2>());

Tensor_2D WR(hidden_neurons, 4);
glorot_uniform_initializer(rng, WR);
regressor_head = new DenseLayer(device, WR, new Sigmoid<2>());

}

private:

Conv2DLayer<DEVICE> *conv2d_0;
MaxPooling<DEVICE> *maxpooling_0;

Conv2DLayer<DEVICE> *conv2d_1;
MaxPooling<DEVICE> *maxpooling_1;

Conv2DLayer<DEVICE> *conv2d_2;
MaxPooling<DEVICE> *maxpooling_2;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;
DropoutLayer<DEVICE, 2, GEN> *dropout;

DenseLayer<DEVICE> *classifier_head;

DenseLayer<DEVICE> *regressor_head;

};
```

这个模型就是我们所知的双头（two-head）模型。该模型有一串卷积层（特征提取层），后面接一个适配层，由此分出两个独立的头：

- 一个用于分类的 softmax 层
- 一个用于回归的全连接层（dense layer）

层的顺序并非由构造函数决定，而是由前向传播与反向传播过程决定。以下代码展示了如何对该模型执行前向传播（forward pass）：

```
void forward(const Tensor_4D &input) {

conv2d_0->forward(input);
maxpooling_0->forward(conv2d_0->get_output());

conv2d_1->forward(maxpooling_0->get_output());
maxpooling_1->forward(conv2d_1->get_output());

conv2d_2->forward(maxpooling_1->get_output());
maxpooling_2->forward(conv2d_2->get_output());

flatten->forward(maxpooling_2->get_output());
dense->forward(flatten->get_output());
dropout->forward(dense->get_output());

classifier_head->forward(dropout->get_output());

regressor_head->forward(dropout->get_output());
}
```

注意，dropout 层的输出被同时前向传播到 classifier_head 与 regressor_head 两个层，从而在该模型中创建出两个分支：

```
dropout->forward(dense->get_output());

classifier_head->forward(dropout->get_output());

regressor_head->forward(dropout->get_output());
```

这个简单的方案确实有效，它把来自之前各层的计算传播到模型的两个头。

现在，我们必须想出一种执行反向计算的方法，将两个独立头的梯度合并，并沿着共享的骨干（trunk）传播。幸运的是，解决方案同样非常简单，如下所示：

```
void backward(const Tensor_2D &classifier_TRUE, const Tensor_2D &regressor_TRUE) {

classifier_head->backward(classifier_TRUE, true);

MSE mse_fn;
const Tensor_2D regressor_upstream = mse_fn.derivative(regressor_TRUE, regressor_head->get_output());
regressor_head->backward(regressor_upstream, true);

// 合并反向传播

Tensor_2D combined_gradient = classifier_head->get_downstream() + regressor_head->get_downstream();

dropout->backward(combined_gradient, true);

dense->backward(dropout->get_downstream(), true);
flatten->backward(dense->get_downstream(), true);

maxpooling_2->backward(flatten->get_downstream(), true);
conv2d_2->backward(maxpooling_2->get_downstream(), true);

maxpooling_1->backward(conv2d_2->get_downstream(), true);
conv2d_1->backward(maxpooling_1->get_downstream(), true);

maxpooling_0->backward(conv2d_1->get_downstream(), true);
conv2d_0->backward(maxpooling_0->get_downstream(), false);

}
```

这里的技巧很直接：在交汇层把两个头的梯度相加。于是，我们把从 softmax 头传播下来的梯度与从回归层传播下来的梯度相加，形成一个单一的合并梯度：

```
// 合并反向传播
Tensor_2D combined_gradient = classifier_head->get_downstream() + regressor_head->get_downstream();
```

合并后的梯度随后流经网络的主干，以拟合特征提取卷积层的卷积核（kernel）。你也许会好奇这个求和从何而来。原因在于，模型的总代价是两端各自计算的损失之和。这源于链式法则（chain rule）：

*导数的和等于和的导数。*

得到的合并梯度就是两个上游梯度之和。

一旦反向步骤算出了梯度，我们就可以像往常一样更新权重：

```
void update(const TYPE learning_rate, int epoch) {
conv2d_0->update(learning_rate, epoch);
conv2d_1->update(learning_rate, epoch);
conv2d_2->update(learning_rate, epoch);
dense->update(learning_rate, epoch);

classifier_head->update(learning_rate, epoch);

regressor_head->update(learning_rate, epoch);
}
```

> **注：** 有些层（如 DropOut 和最大池化）没有可训练的权重需要更新。

模型终于定义完成。现在，我们可以开始训练，详见下一节。

### 实验所用的数据

在本实验中，我们将用 Oxford Pet Dataset 训练目标定位模型，这正是上一个实验所用的数据集。该数据集包含 7000 多张猫和狗的图像。每张图像都对应一个 XML 文件，其中包含边界框标注、物体类别（狗或猫）以及其他元数据。请看下面的例子：

```
<annotation>
<folder>OXIIIT</folder>
<filename>staffordshire_bull_terrier_177.jpg</filename>
<source>
<database>OXFORD-IIIT Pet Dataset</database>
<annotation>OXIIIT</annotation>
<image>flickr</image>
</source>
<size>
<width>500</width>
<height>375</height>
<depth>3</depth>
</size>
<segmented>0</segmented>
<object>
<name>dog</name>
<pose>Frontal</pose>
<truncated>0</truncated>
<occluded>0</occluded>
<bndbox>
<xmin>244</xmin>
<ymin>105</ymin>
<xmax>345</xmax>
<ymax>211</ymax>
</bndbox>
<difficult>0</difficult>
</object>
</annotation>
```

这个文件中包含的信息比我们所需的更多，例如姿态（pose）、是否困难（difficult）等。

> **注：** 使用 XML 来标注数据集已经过时。现代数据集使用更紧凑的格式。

我们可以使用一个工具函数来加载数据，如下所示：

```
std::cout << "Loading the data, please wait!\n";
auto [training_data, validation_data] = load_oxford_pets_dataset(datapath, rng, 0.8);
std::cout << "Data loaded!\n";
```

> **注：** 本实验的源代码可在 GitHub 上的本书仓库中找到。

数据加载完成后，我们就可以像往常一样训练模型了。同样，我们将使用数据增强来实现正则化。尽管数据增强在本书此时已不是新概念，但仍有几个重要细节必须说明。

### 数据增强与标注

有一点必须在此强调：平移、旋转、拉伸、裁剪、缩放、翻转等会改变空间特征的增强方式，需要相应地调整边界框坐标，如下图所示：

![](images/Figure_17.8.png)

**图 17.8：标注与数据增强**

在这个例子中，图像被水平翻转，并沿垂直方向平移了少量像素。当然，边界框坐标也必须更新以反映这些变化。

由于平移甚至图像缩放而重新定义边界框，不过是一个线性代数练习。然而，因数据增强而旋转边界框就没那么简单了。

事实上，旋转后的边界框的边必须与增强后图像的边平行，如下图所示：

![](images/Figure_17.9.png)

**图 17.9：旋转边界框**

下一个主题将介绍在旋转之后为边界框找到合适旋转角度的步骤。

### 旋转边界框

增强后旋转得到的边界框可以分两步求得。首先，我们用旋转原始图像所用的同一个 warp 变换来旋转原始边界框：

![](images/Figure_17.10.png)

**图 17.10：旋转边界框**

这个旋转后的边界框并不适合用于训练模型，因为它的边与增强后图像的边不平行。可以通过用一个能包住旋转后边界框的新边界框来替换它来修复，如下图所示：

![](images/Figure_17.11.png)

**图 17.11：修复边界框旋转**

最后一个边界框就是我们想要的增强后边界框。这一操作由以下函数实现：

```
void processing_image(cv::Mat &src, cv::Mat &dest, int &xmin, 
int &ymin, int &xmax, int &ymax) {

cv::Mat flipped, rotated;

if (distribution(rng) > 0.5) {
flipped = horizontal_flip(src);

int temp = src.cols - xmax;
xmax = src.cols - xmin;
xmin = temp;

} else {
flipped = src;
}

int angle = static_cast<int>((2.f * distribution(rng) - 1.f) * 15);
int vertical_delta = static_cast<int>((2.f * distribution(rng) - 1.f) * src.rows * 0.1);
int horizontal_delta = static_cast<int>((2.f * distribution(rng) - 1.f) * src.cols * 0.1);

dest = rotate_and_translate(flipped, angle, horizontal_delta, vertical_delta);

// 更新边界框

// 平移
xmin += horizontal_delta;
xmax += horizontal_delta;

ymin += vertical_delta;
ymax += vertical_delta;

// 旋转

if (angle != 0) {

float c_x = src.cols / 2;
float c_y = src.rows / 2;

float angle_rad = M_PI * angle / 180.;

float cos_a = std::cos(angle_rad);
float sin_a = std::sin(angle_rad);

float x1 = c_x + cos_a * (xmin - c_x) - sin_a * (ymin - c_x);
float y1 = c_y + sin_a * (xmin - c_y) + cos_a * (ymin - c_y);

float x2 = c_x + cos_a * (xmax - c_x) - sin_a * (ymin - c_x);
float y2 = c_y + sin_a * (xmax - c_y) + cos_a * (ymin - c_y);

float x3 = c_x + cos_a * (xmax - c_x) - sin_a * (ymax - c_x);
float y3 = c_y + sin_a * (xmax - c_y) + cos_a * (ymax - c_y);

float x4 = c_x + cos_a * (xmin - c_x) - sin_a * (ymax - c_x);
float y4 = c_y + sin_a * (xmin - c_y) + cos_a * (ymax - c_y);

// 获取与图像边平行的新边界框

xmin = static_cast<int>(std::min(x1, x4));
xmax = static_cast<int>(std::max(x2, x3));
ymin = static_cast<int>(std::min(y1, y2));
ymax = static_cast<int>(std::max(y3, y4));
}

}
```

该代码如下图所示：

![](images/Figure_17.12.png)

**图 17.12：增强旋转后计算边界框的步骤**

processing_image(...) 中余弦与正弦的连乘，是对 OpenCV 的 cv::warp(...) 函数里由单应矩阵（homography）执行的图像旋转的手写实现。

有时，数据增强的变换会产生损坏的样本。下一节讨论这种情况。

### 破坏性增强

值得注意的是，有些变换可能是破坏性的。请看下面这个宠物头部跑出图像边界的例子：

![](images/Figure_17.13.png)

**图 17.13：破坏性增强**

最好不允许出现这类变换。如果它们很少见且难以避免，一个简单的解决办法是用一个随机的小边界框替换原始边界框，如下所示：

![](images/Figure_17.14.png)

**图 17.14：破坏性增强的变通方案**

增强流程确定之后，我们就可以进入模型训练了。

### 训练混合模型

训练该模型 40 个轮次（epoch），得到如下输出：

![](images/Figure_17.15.png)

**图 17.15：训练混合模型**

> **注：** 请记住，由于权重初始化、批量（batching）与数据增强的随机性，结果可能会有所不同。

这个混合模型的双输出使指标数量翻倍。我们现在来看看它们。

首先，我们有一组在训练数据集上计算的评价指标：

- cla train loss：分类训练损失（代价）。越低越好。
- reg train loss：回归训练损失。越低越好。
- cla train acc：在训练集上计算的准确率。越高越好。

接下来，是同一组指标，但在验证数据集上计算：

- cla train loss：分类验证损失。越低越好。
- reg train loss：回归验证损失。越低越好。
- val acc：验证训练准确率。越高越好。

训练指标与验证指标差别不大。这是因为我们在此处使用了两种正则化技术：数据增强与 DropOut。若没有它们，由于训练样本数量较少，拟合过程很可能会产生一个过拟合（overfitted）模型。

我们可以查看验证准确率，其最大值为 80%。我们将把这个值作为该模型的参考。

让我们打印一些图像、它们的真实标注以及预测边界框：

![](images/Figure_17.16.png)

**图 17.16：真实标注与相应的预测边界框**

它们看起来与只用回归的模型所取得的预测一样好或一样差。此时，我们希望量化这些边界框预测到底有多好。交并比（Intersection over Union，IoU）正是为此任务设计的评价指标，下一节将展开讨论。

## 使用 IoU 比较边界框预测

一个目标定位模型的预测会输出两条信息：物体的类别与物体的边界框。虽然准确率（accuracy）能很好地说明模型在一个（平衡的）数据集上的表现，但要评估预测边界框的性能却不容易。

带着这一挑战，深度学习社区开发出了 IoU——一个用来计算边界框预测器性能的简易评价指标 [3]。

解释 IoU 工作原理最简单的方式如下面的图所示：

![](images/Figure_17.17.png)

**图 17.17：IoU 公式的图形化表示**

顾名思义，IoU 由预测边界框与真实标注边界框的交集（intersection）与并集（union）之比计算得出。我们可以使用以下函数来计算 IoU：

```
TYPE intersection_over_union(const BoundingBox &A, const BoundingBox &B) {
TYPE result = TYPE(0.);

// 计算交集面积
TYPE xA = std::max(A.xmin, B.xmin);
TYPE yA = std::max(A.ymin, B.ymin);
TYPE xB = std::min(A.xmax, B.xmax);
TYPE yB = std::min(A.ymax, B.ymax);
TYPE intersection_area = std::max(0, xB - xA) * std::max(0, yB - yA);

// 计算并集
TYPE area_A = (A.xmax - A.xmin) * (A.ymax - A.ymin);
TYPE area_B = (B.xmax - B.xmin) * (B.ymax - B.ymin);
TYPE union_area = area_A + area_B - intersection_area;

if (union_area > TYPE(0.)) {
result = intersection_area / union_area;
}
return result;
}
```

我们可以通过两种相反的极端情形来理解 IoU：

- 如果预测的边界框与真实标注边界框在任何点上都不重叠，那么交集为零，结果 IoU 也为零。这是最糟糕的情形，预测完全无法提供哪怕粗略的近似。
- 如果预测的边界框完美贴合真实标注边界框，那么交集面积等于并集面积。此时 IoU 为 1。

任何其他预测边界框与真实标注边界框部分重叠的中间情形，都会给出一个介于 0 和 1 之间的值。请参考下图：

![](images/Figure_17.18.png)

**图 17.18：针对不同的配置计算 IoU**

IoU 越高，预测越好。让我们用前面的模型查看一些预测及其对应的 IoU：

![](images/Figure_17.19.png)

**图 17.19：定位宠物并计算 IoU**

对最后一个模型在验证数据集上的每个预测都计算 IoU，再对结果取平均，得到一个均值 0.36：

![](images/2.jpg)

这个值有多好？回答这个问题的最佳方式，是把这个结果与另一个模型所达到的 IoU 进行比较，如下一节所示。

## 实验 3：使用迁移学习并微调

我们可以像复用任何其他模型一样，复用预训练模型来构建目标定位系统。在这个新实验中，我们将复用已在 ImageNet 权重上预训练的 VGG16 网络，来构建一个新的目标定位模型：

![](images/Figure_17.20.png)

**图 17.20：复用 VGG16 与 ImageNet 来构建目标定位模型**

这项技术被称为迁移学习（transfer learning）。

> **注：** 迁移学习在上一章已介绍。

图中显示，我们在回归头之前又加入了 3 个全连接层。还要注意，我们将解冻（unfreeze）VGG16 的最后一个卷积层，目标是微调我们新模型的性能。请看以下实现：

```
template <typename DEVICE, typename GEN>
class Model {

public:

Model(DEVICE &device, GEN &rng, int img_size): IMG_SIZE(img_size) {
const int kernel_size = 3;
const int channels = 3;

const int hidden_neurons = 512;
const int num_classes = NUMBER_CLASSES;

Tensor_4D block1_conv1_kernel(kernel_size, kernel_size, 3, 64);
load_tensor_from_file(block1_conv1_kernel, "data/vgg16/imagenet/block1_conv1_kernel.txt");
block1_conv1 = new Conv2DLayer(device, block1_conv1_kernel, block1_conv1_bias, new ReLU<4>());

Tensor_4D block1_conv2_kernel(kernel_size, kernel_size, 64, 64);
load_tensor_from_file(block1_conv2_kernel, "data/vgg16/imagenet/block1_conv2_kernel.txt");
block1_conv2 = new Conv2DLayer(device, block1_conv2_kernel, block1_conv2_bias, new ReLU<4>());

block1_pool = new MaxPooling(device, 2);

Tensor_4D block2_conv1_kernel(kernel_size, kernel_size, 64, 128);
load_tensor_from_file(block2_conv1_kernel, "data/vgg16/imagenet/block2_conv1_kernel.txt");
block2_conv1 = new Conv2DLayer(device, block2_conv1_kernel, block2_conv1_bias, new ReLU<4>());

Tensor_4D block2_conv2_kernel(kernel_size, kernel_size, 128, 128);
load_tensor_from_file(block2_conv2_kernel, "data/vgg16/imagenet/block2_conv2_kernel.txt");
block2_conv2 = new Conv2DLayer(device, block2_conv2_kernel, block2_conv2_bias, new ReLU<4>());

block2_pool = new MaxPooling(device, 2);

// 此处加载更多 VGG 块 ...

Tensor_4D block5_conv3_kernel(kernel_size, kernel_size, 512, 512);
load_tensor_from_file(block5_conv3_kernel, "data/vgg16/imagenet/block5_conv3_kernel.txt");
block5_conv3 = new Conv2DLayer(device, block5_conv3_kernel, block5_conv3_bias, new ReLU<4>());

block5_pool = new MaxPooling(device, 2);

flatten = new FlattenLayer<DEVICE, 4>(device);
int reduced_image_size = IMG_SIZE / 32;
const int flatten_size = reduced_image_size * reduced_image_size * 512;

Tensor_2D WD(flatten_size, hidden_neurons);
glorot_uniform_initializer(rng, WD);
dense = new DenseLayer(device, WD, new ReLU<2>());

Tensor_2D WC(hidden_neurons, num_classes);
glorot_uniform_initializer(rng, WC);
classifier_head = new SoftmaxCrossEntropyLayer(device, WC);

Tensor_2D WR_3(hidden_neurons, 128);
glorot_uniform_initializer(rng, WR_3);
regressor_neck_3 = new DenseLayer(device, WR_3, new ReLU<2>());

Tensor_2D WR_2(128, 64);
glorot_uniform_initializer(rng, WR_2);
regressor_neck_2 = new DenseLayer(device, WR_2, new ReLU<2>());

Tensor_2D WR_1(64, 32);
glorot_uniform_initializer(rng, WR_1);
regressor_neck_1 = new DenseLayer(device, WR_1, new ReLU<2>());

Tensor_2D WR(32, 4);
glorot_uniform_initializer(rng, WR);
WR = WR * WR.constant(0.001);
regressor_head = new DenseLayer(device, WR, new Sigmoid<DEVICE, 2>(device));

// 微调。为最后一个 VGG 层设置优化器
block5_conv3->set_kernels_optimizer(Adam<4>());

}

private:
// VGG16 特征提取器
Conv2DLayer<DEVICE> *block1_conv1;
Conv2DLayer<DEVICE> *block1_conv2;
MaxPooling<DEVICE> *block1_pool;

Conv2DLayer<DEVICE> *block2_conv1;
Conv2DLayer<DEVICE> *block2_conv2;
MaxPooling<DEVICE> *block2_pool;

Conv2DLayer<DEVICE> *block3_conv1;
Conv2DLayer<DEVICE> *block3_conv2;
Conv2DLayer<DEVICE> *block3_conv3;
MaxPooling<DEVICE> *block3_pool;

Conv2DLayer<DEVICE> *block4_conv1;
Conv2DLayer<DEVICE> *block4_conv2;
Conv2DLayer<DEVICE> *block4_conv3;
MaxPooling<DEVICE> *block4_pool;

Conv2DLayer<DEVICE> *block5_conv1;
Conv2DLayer<DEVICE> *block5_conv2;
Conv2DLayer<DEVICE> *block5_conv3;
MaxPooling<DEVICE> *block5_pool;

FlattenLayer<DEVICE, 4> *flatten;
DenseLayer<DEVICE> *dense;

// 头（heads）

DenseLayer<DEVICE> *classifier_head;

DenseLayer<DEVICE> *regressor_head;
DenseLayer<DEVICE> *regressor_neck_1;
DenseLayer<DEVICE> *regressor_neck_2;
DenseLayer<DEVICE> *regressor_neck_3;

};
```

> **注：** 复用 VGG16 与 ImageNet 权重的细节，已在第 16 章《利用迁移学习提升训练性能》中讲解。

同样，我们使用 load_tensor_from_file() 在模型实例化时从文件预加载 ImageNet 权重。

在本实验中，我们冻结了几乎全部（但并非全部）VGG 层，只保留最后一个卷积层为可训练状态（注意，最大池化层没有可训练的状态）。因此，backward() 方法非常简单：

```
void backward(const Tensor_2D &classifier_TRUE, const Tensor_2D &regressor_TRUE) {

classifier_head->backward(classifier_TRUE, true);

MSE mse_fn;
const Tensor_2D regressor_upstream = mse_fn.derivative(regressor_TRUE, regressor_head->get_output());
regressor_head->backward(regressor_upstream, true);
regressor_neck_1->backward(regressor_head->get_downstream(), true);
regressor_neck_2->backward(regressor_neck_1->get_downstream(), true);
regressor_neck_3->backward(regressor_neck_2->get_downstream(), true);

// 合并反向传播

Tensor_2D combined_gradient = classifier_head->get_downstream() + regressor_neck_3->get_downstream();

dense->backward(combined_gradient, true);

// 微调。对最后一个 VGG 层执行反向传播
flatten->backward(dense->get_downstream(), true);
block5_pool->backward(flatten->get_downstream(), true);
block5_conv3->backward(block5_pool->get_downstream(), false);

}
```

正如上一个实验所解释的，我们把两个分支（分类头与回归头）合并，在交汇层形成一个唯一的梯度。

由于存在被冻结的层，update 方法实际上只更新四个层：

```
void update(const TYPE learning_rate, int epoch) {
dense->update(learning_rate, epoch);

classifier_head->update(learning_rate, epoch);

regressor_head->update(learning_rate, epoch);
regressor_neck_1->update(learning_rate, epoch);
regressor_neck_2->update(learning_rate, epoch);
regressor_neck_3->update(learning_rate, epoch);

block5_conv3->update(learning_rate, epoch);
}
```

用 Oxford Pet Dataset 训练该模型 5 个轮次（epoch），得到如下输出：

![](images/Figure_17.21.png)

**图 17.21：训练一个基于 VGG16、带微调并使用 Oxford Pets 数据库（Oxford Pets Database）的模型**

新模型在分类准确率与回归损失方面，性能都明显优于之前的模型。让我们在验证数据上抽取一些边界框预测：

![](images/Figure_17.22.png)

**图 17.22：验证数据上边界框检测的示例**

所达到的验证回归损失（0.00918072）非常接近训练回归损失（0.0109948），说明没有过拟合。

> **注：** 在混合模型中，一个分支可能过拟合，而另一个分支则不会。欠拟合（underfitting）也是同样的情况。

| Experiment（实验） | IoU | Regression loss（回归损失） | Classification accuracy（分类准确率） |
|---|---|---|---|
| Training a regression model（训练一个回归模型） | n.a. | 0.012 | n.a. |
| Training an object localization model（训练一个目标定位模型） | 0.36 | 0.022 | 80.18% |
| Reusing ImageNet weights with VGG16 architecture（以 VGG16 架构复用 ImageNet 权重） | 0.52 | 0.009 | 99.59% |

表 17.2：实验结果

一个正则化损失（例如 0.01）意味着什么？由于我们使用的 MSE，可以计算得出预测边界框与真实标注边界框坐标 x1、y1、x2、y2 之间平均距离的一个粗略近似。由于这些值在 [0..1] 区间内变化，可知每个边界框坐标的平均误差约为 10%。当然，这是一个平均值。请注意，有些样本的预测并不准确，超出了这一百分比：

![](images/Figure_17.23.png)

**图 17.23：验证数据上不准确的边界框预测示例**

因此，这个新模型的平均 IoU 为 0.52。把这个结果与从零训练的模型所得的平均 IoU 相比，再次表明迁移学习是构建新模型时一种强大且便捷的技术。

在本实验中，我们使用了一种称为微调（fine-tuning）的技术。一般来说，带微调的训练需要更多的计算量与时间才能收敛。事实上，使用微调并不总是值得。下一主题将讨论这一点。

### 何时使用微调

在微调中，预训练模型中的一个或多个层会在训练循环中被训练。也就是说，在微调时，我们解冻预训练模型顶部（top）的少数几层。

在最后一个例子中，对模型进行微调带来的实际收益其实并不显著。实际上，我们在此处使用该技术只是为了演示其用法。在实际场景中，微调更适用于那些拥有大致相当数量的数据来重新训练被解冻层的情况。

> **注：** 微调适用于拥有大型训练数据集的场景。

请注意，在例子中，我们复用的模型是在 ImageNet 数据集上训练的，该模型很可能使用了 150 万张图像进行训练。然而，我们却用一个非常小的数据集（约 3k 张图像）来重新训练该层，这无法提供同样的泛化（generalization）训练经验。

## 本章小结

本章使用 Oxford Pet 数据集介绍了目标定位系统这一项目。借助本书讨论的反向传播及其他技术，我们开发了一个模型，学会了如何找出图像中所描绘宠物（狗或猫）的边界框与品种。

这个例子展示了如何构建具有多个分支的更复杂模型，以便在单次推理（inference）中执行不同任务，例如分类与回归。我们学习了如何训练这样的混合模型——通过使用不同的代价函数，以更好地拟合各分支输出的数据类型与任务。

最后，我们重温了迁移学习这一主题，提升了模型性能，并且这一次使用微调来更新 VGG 的最后一层。

## 练习

1. 重新运行实验 2，为回归头加入一个 3 层颈（neck），类似于我们在实验 3 中的做法。
1. 考虑最后一个复用 VGG 预训练网络来训练模型的实验。比较在最后一层 VGG 不进行微调的情况下训练模型的结果，并解释你的发现。

## 参考文献

[1] The Boston Housing Dataset, available at **https://www.cs.toronto.edu/~delve/data/boston/bostonDetail.html**

[2] The Oxford Pets III, available at **https://www.robots.ox.ac.uk/~vgg/data/pets/**

[3] Rezatofighi, Hamid and Tsoi, Nathan and Gwak, JunYoung and Sadeghian, Amir and Reid, Ian and Savarese, Silvio, Generalized Intersection over Union, IEEE Conference on Computer Vision and Pattern Recognition, 2019.

Join our book's Discord space

Join the book's Discord Workspace for Latest updates, Offers, Tech happenings around the world, New Release and Sessions with the Authors:

**https://discord.bpbonline.com**

![](images/fm1.png)
