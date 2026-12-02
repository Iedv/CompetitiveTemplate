//! title: 杜教筛（通用模板）
//! complexity: O(n^(2/3))（预处理阈值为 $n^(2/3)$）
//! tags: 数论, 积性函数, 前缀和, 杜教筛
//! source: 模板（自写）

杜教筛：求积性函数 $f$ 的前缀和 $S(n) = sum_(i=1)^n f(i)$。找一个辅助函数 $g$，令
$h = f * g$（狄利克雷卷积），由
$sum_(i=1)^n h(i) = sum_(i=1)^n g(i) · S(n slash i)$
整理出递推
$g(1) S(n) = sum_(i=1)^n h(i) - sum_(l=2)^n (g(r) - g(l-1)) S(n slash l)$，
用整除分块 + 记忆化求 $S(n)$。

*用法*：

```
// pre_f 是 f 的前缀和表，长度为阈值 N（例如 2e6）：
std::vector<i64> pre_f = ...;
DuSieve<i64> ds(pre_f);

// d_conv(n) = sum_{i=1}^n (f * g)(i)   （即上面公式里的 sum h）
// sum_g(x)  = sum_{i=1}^x g(i)
i64 ans = ds.query(n, d_conv, sum_g);
```

*注意*：
- 模板里 `T res = d_conv(n);` 之后直接减，*隐含假设 $g(1) = 1$*；若 $g(1) != 1$ 需自行除以 $g(1)$。
- `pre_f` 的规模决定阈值：查询 `n < pre_f.size()` 直接返回，否则记忆化（`std::map`）。
  预处理越大越快，一般取 $N approx n^(2/3)$。
- 用 `std::map` 存记忆化，常数偏大；若 $n$ 固定且反复查询，用同目录的 `DuSieveFixed`（数组记忆化）更好。
