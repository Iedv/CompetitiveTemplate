//! title: (反)四边形不等式 DP · 1D/2D 分层（逐层分治）
//! complexity: O(K n log n) 次 w 求值，O(K n) 空间
//! tags: DP优化, 四边形不等式, 决策单调性, 分层DP, 分治
//! source: 模板（自写）

*形式*：$f_(k,i) = "opt"_(j <= i) ( f_(k-1,j) + w(j,i) )$，$1 <= k <= K$，$1 <= i <= n$。
状态二维（$k$ 层、$i$ 位置），但转移只用*上一层*，故每层独立，分别做分治优化。
常见的分区形 $f_(k,i) = min_(1<=j<=i) f_(k-1,j-1) + w(j,i)$，只需定义 $W(j,i) := w(j+1,i)$
（成本函数左端点整体减 1）后传入即可，此时模板里的决策 $j$ 对应原式的 $j-1$。

*前提*：每层 $"opt"(k,i)$ 关于 $i$ 单调，方向由参数 `inc` 指定（最常用 $min + "QI"$ => `inc = true`）。
基态 $f_(0,0) = 0$，其余 $f_(0,i) = ±"INF"$（构造函数已设好）。

*用法*：
```
auto w = [&](int j, int i) -> long long { return cost(j, i); };
QuadrangleLayered<long long, decltype(w)> dp(n, K, w, /*maximize=*/false, /*inc=*/true);
dp.run();              // 填 dp.f[k][i]
// 答案 = dp.f[K][n]
```

*决策域与非法决策*：模板扫描 $j in ["ql", min("qr", i)]$（允许 $j = i$）；若要求 $j < i$，请在 $w$ 中
对 $j >= i$ 返回 $±"INF"$。上一层的不可达态（$±"INF"$）与非法决策都会被跳过。

*注意*：与 1D/1D 静态同用时，注意每层都要满足决策单调的前提；若某层的 $w$ 不满足，结果会错。
