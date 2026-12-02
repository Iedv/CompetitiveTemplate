//! title: (反)四边形不等式 DP · 1D/1D 动态（二分队列 / 二分栈）
//! complexity: O(n log n) 次 w 求值，O(n) 空间
//! tags: DP优化, 四边形不等式, 决策单调性, 二分队列, 二分栈
//! source: 模板（自写）

*形式*：$f_i = "opt"_j ( "base"_j + w_(j,i) )$，$1 <= i <= n$。在线算法按 $i$ 递增扫描，决策随扫描逐个加入，
适合 $w$ 只能在线算、或决策集受限的场合。本文件提供两个结构：

+ *`QuadrangleMonotoneQueue`*：$"opt"$ 非降；只对状态 $x > j$ 生效（先查询后加入）。
  自己转移时 `base_j = f_j`（$f_0 = 0$），静态时 `base_j = g_j`。
+ *`QuadrangleMonotoneStack`*：$"opt"$ 非增；对状态 $x >= j$ 生效（先加入后查询）。
  自己转移时 `base_j = f_(j-1)`（分区形，$f_0 = 0$），静态时 `base_j = g_j`。

$min + "QI"$ 或 $max + "anti"$ 都归结为 $"opt"$ 非降 => 用*队列*；非增 => 用*栈*。

*退化提醒*：对「自己转移 + 决策集为全部 $j < i$」的三角形，$"opt"$ 只可能非降（因为 $"opt"(1)=0$，
若非增则归纳得 $"opt"(2)="opt"(3)=...=0$），没有非增版本。非增只出现在：静态 `base`；或分区形
自己转移 $f_i = max_(1<=j<=i) f_(j-1) + w(j,i)$（典型 [JSOI2011] 柠檬 P5504，再配合「只在同色决策间
插入」来限缩决策集）。

*用法（队列 · 自己转移，诗人小 G 型）*：
```
auto w = [&](int j, int i) -> long long { long long d = pref[i] - pref[j]; return d * d; };
QuadrangleMonotoneQueue<long long, decltype(w)> q(n, w, false, true);
q.run();               // 答案在 q.f[1..n]
```
*用法（栈 · 分区自己转移）*：$f_i = max_(1<=j<=i) f_(j-1) + w(j,i)$
```
QuadrangleMonotoneStack<long long, decltype(w)> st(n, w, true, true);
st.run();              // 答案在 st.f[1..n]
```

*实现要点*：队列/栈里每个候选决策记录它成为最优的区间 $[L,R]$（栈还记被反超位置 `die`），
插入新决策时用二分找「分界点」，把被支配的区间弹掉；查询时在队首/栈顶取当前最优。非法决策
（`base` 为 $±"INF"$ 或 $w$ 返回 $±"INF"$）会被跳过。
