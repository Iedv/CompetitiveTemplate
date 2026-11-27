# Competitive Template

个人算法竞赛模版

## 主要用途

1. 参与线上比赛（CodeForces，AtCoder）方便复制
2. 线下训练方便抄写

## 实现目标

1. 功能正确
2. 运行高效
3. 码量小
4. 封装完善

## 目前问题

1. 封装很不完善，并且近期不打算改
2. 缺少很多大码量的板子，因为还没学会

## 状态标注

> 详细检查过程与证据见上级目录的 `CompetitiveTemplate_检查报告.md`。

### 未完成 / 已知问题

- `SegTrees/SingleOperationTree_FULL.cpp`：**半成品草稿，暂不可用**。
  - `pull()` 使用了未定义的 `F`，一旦实例化 `SegTree<T>` 就会编译失败；
  - `apply()` / `push()` 为空，`init()` 只接受 `std::vector<int>`；
  - 示例类型 `Min` 用 `2e16` 初始化 `int`，存在整型溢出。

### 未验证（缺少题面或依赖上下文，尚未独立测试）

- `BST/260712DynamicArray.cpp`：整体 `solve()` 依赖具体题面，未验证输出语义；仅其底层 FHQ-Treap 结构经过随机对拍验证。
- `TreeDecomposition/CentroidDecomposition251027.cpp`：代码片段，依赖外部符号 `n, g, d, q, ans, m`，无法单独编译/测试。
- `Flow/MPM IS NOT CODED BY MYSELF`：空文件（仅作备注）。
- 各 `*.md`、`README.md`、`great_plan.md`、`Naming Rule.txt`、`primes.md`：文档，无代码。

### 使用注意

- `String/250828manacher.cpp`、`Poly/FFT/250820FFT.cpp`、`Poly/NTT/250820NTT.cpp` 的参数是 `auto`（按值传递），需传**裸指针**（如 `d.data()` / `a.data()`），传 `std::vector` 会静默丢弃结果。
- `Flow/` 下的 `Graph::add` 只加**一条有向边**，反向边需自行添加：`g.add(u, {v, c}); g.add(v, {u, 0});`。
