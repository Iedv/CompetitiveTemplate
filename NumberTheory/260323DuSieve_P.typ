//! title: 杜教筛（数组记忆化版 + μ/φ 示例）
//! complexity: O(n^(2/3))
//! tags: 数论, 积性函数, 杜教筛, 欧拉函数, 莫比乌斯函数
//! source: Luogu P4213（例题，自写）

在通用杜教筛基础上，本文件额外给出一个*数组记忆化的定 $n$ 版本* `DuSieveFixed`，以及
求 $sum phi$、$sum mu$ 的完整示例（Luogu P4213）。

*`DuSieveFixed` 与 `DuSieve` 的区别*：`DuSieve` 用 `std::map` 记忆化、支持任意 $n$；
`DuSieveFixed` 在构造时先把所有 $n slash i$ 离散化到数组 `w`，用 `id1/id2` 定位（与 Min_25 相同技巧），
把记忆化从 `map` 换成 `O(sqrt(n))` 的数组 `memory`，常数小很多，*代价是只能查构造时给定的那个 $n$*。

*用法*：

```
// 预处理阈值内的 mu、phi 及其前缀和（mu[]、phi[] 已是前缀和）
DuSieveFixed<i64> ds(n, phi, sum_n, sum_one);   // 求 sum_{i<=n} phi(i)
std::cout << ds.query();
DuSieveFixed<i64> ds2(n, mu, sum_epsilon, sum_one);
std::cout << ds2.query();
```

- `d_conv(n) = sum_{i=1}^n (f * g)(i)`：求 $phi$ 时取 $g = 1$，$h = phi * 1 = "id"$，故 `d_conv = sum_n`；
  求 $mu$ 时取 $g = 1$，$h = mu * 1 = epsilon$，故 `d_conv = sum_epsilon`。
- `g(1) = 1`（`sum_one`/`sum_epsilon` 均满足），故模板无需除以 $g(1)$。

*注意*：
- 阈值常量 `N = 2e6` 可按需调整；构造 `DuSieveFixed` 需要传入*已经是前缀和*的 `pre_f` 数组。
- 全局用了 `new DuSieve<i64>(...)` 且未 `delete`（进程级生命周期，可接受），也可换成静态对象。
