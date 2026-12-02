//! title: 四边形不等式 DP · 2D/1D（Knuth / Knuth-Yao 优化）
//! complexity: O(n²) 时间与空间
//! tags: DP优化, 四边形不等式, 区间DP, 区间合并, Knuth
//! source: 模板（自写）

*形式*：$f_(l,r) = min_(l <= k < r) ( f_(l,k) + f_(k+1,r) ) + w(l, r)$，$1 <= l < r <= n$，$f_(i,i) = 0$。
即把区间 $[l,r]$ 拆成 $[l,k]$ 与 $[k+1,r]$ 合并，额外代价 $w(l,r)$（如石子合并）。

*条件（仅此一种方向；区间合并没有「反四边形不等式」版本）*：
+ $w$ 满足四边形不等式 QI：$a<=b<=c<=d$ => $w(a,c) + w(b,d) <= w(a,d) + w(b,c)$；
+ $w$ 满足区间包含单调：$a<=b<=c<=d$ => $w(b,c) <= w(a,d)$。

则 $f$ 也满足 QI，且最优决策满足 $"opt"_(l,r-1) <= "opt"_(l,r) <= "opt"_(l+1,r)$，
于是第三层只在 $["opt"_(l,r-1), "opt"_(l+1,r)]$ 内枚举 $k$，总复杂度降到 $O(n^2)$。

*用法*：
```
auto w = [&](int l, int r) -> long long { return pre[r] - pre[l - 1]; };  // 石子合并
QuadrangleKnuth<long long, decltype(w)> dp(n, w);
dp.run();
// 答案 = dp.f[1][n]
```

*实现要点*：按区间长度 `len` 从小到大递推；`opt[i][i] = i` 作为 $"len"=2$ 时的决策边界；
枚举范围先对 $[l, r-1]$ 裁剪。非法/越界的 $k$ 已被夹到合法区间。
