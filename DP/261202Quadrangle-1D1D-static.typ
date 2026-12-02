//! title: (反)四边形不等式 DP · 1D/1D 静态（分治）
//! complexity: O(n log n) 次 w 求值，O(n) 空间
//! tags: DP优化, 四边形不等式, 决策单调性, 分治
//! source: 模板（自写）

*形式*：$f_i = min_(j <= i) ( g_j + w_(j,i) )$，$1 <= i <= n$。其中 $g$ 是*已知*数组、与待求的 $f$
无关（右端不依赖本层的 $f$），所以所有 $f_i$ 可离线求出。分治把决策枚举量从 $O(n^2)$ 降到 $O(n log n)$。
（若右端用到 $f$ 自己，请用 1D/1D 动态的二分队列。）

*前提*：最优决策 $"opt"(i)$ 关于 $i$ 单调，方向由参数 `inc` 指定（非降 `true` / 非增 `false`）。
- 四边形不等式 QI（「交叉 <= 包含」）：$a<=b<=c<=d$ 时 $w(a,c)+w(b,d) <= w(a,d)+w(b,c)$；
- 反四边形不等式 anti（「交叉 >= 包含」）：同序时 $w(a,c)+w(b,d) >= w(a,d)+w(b,c)$。
- $min + "QI"$ => $"opt"$ 非降，`inc = true`；$max + "anti"$ 同理。
- $min + "anti"$ 或 $max + "QI"$ => 方向相反（`inc = false`），但在 $j<i$ 的三角决策域上未必严格，用前先打表。

*用法*：
```
auto w = [&](int j, int i) -> long long { long long d = pref[i] - pref[j]; return d * d; };
QuadrangleDivideConquer<long long, decltype(w)> dp(n, w, /*maximize=*/false, /*inc=*/true);
dp.g = g;          // 决策 j 的已知基态（不设则全 0）
dp.run();          // 填 dp.f[1..n]，根决策域默认 [0, n]
dp.run(1, n);      // 也可指定根决策域（如分区形决策从 1 起）
```

*决策域与非法决策*：模板扫描 $j in ["ql", min("qr", i)]$（允许 $j = i$）。若要求 $j < i$，
请在 $w$ 中对 $j >= i$ 返回 $±"INF"$；模板按 $|g_j + w(j,i)| >= "INF" slash 2$ 跳过这些候选。

*证明（$min + "QI"$ => $"opt"$ 非降）*：反设 $i < i'$ 且 $"opt"(i) = q > p = "opt"(i')$，则 $p < q < i < i'$。
由最优性 $g_q + w(q,i) <= g_p + w(p,i)$ 与 $g_p + w(p,i') <= g_q + w(q,i')$ 相加得
$w(q,i) + w(p,i') <= w(p,i) + w(q,i')$。再由 QI 对 $(p,q,i,i')$ 有反向不等式，两者夹逼得等号，矛盾。
