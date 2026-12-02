//! title: ISAP 最大流（SAP + gap 优化）
//! complexity: O(V²E)
//! tags: 网络流, 最大流, 距离标号, gap 优化
//! source: 模板（自写）

ISAP 是「距离标号 + 沿允许弧增广」的最大流算法：以汇点 $T$ 为根做一次 BFS 得到各点的距离标号
$d(u)$（到 $T$ 的距离），随后只沿 $d(v) = d(u) - 1$ 的允许弧（即沿标号递减）增广；某点无允许弧可走时
把它重标号为 $min_(v in N^+(u), c_(u v) > 0) d(v) + 1$，并用 *gap 优化*（一旦某个距离值的点数
落到 $0$，说明出现断层，立即终止）来剪枝。相比 Dinic 不用反复 BFS，常数与形态在稠密图上更稳。

*建图约定*：与 `Dinic` 完全相同——`Graph<T>` 的边权存 `{to, cap}`，`add(u, e)` 只加有向边，
反向边要紧接着手动加：

```
Graph<std::pair<int, long long>> g(n);
g.add(u, {v, c});
g.add(v, {u, 0});
long long ans = Flow(g, S, T);
```

*实现要点*：
- BFS 从汇点 $T$ 出发，`dep[T] = 1`，`dep[u]` 即到 $T$ 的距离；若无解（`dep[S] == 0`）直接返回。
- 初始统计 `gap[]` 后，只要 `dep[S] <= n` 就继续：每轮把当前弧 `cur` 复位，从 $S$ 增广；
  汇点距离超过 $n$ 视为不可达，外层循环结束。
- `dfs` 中若无法继续推进，则 `gap[dep[u]]--; dep[u]++; gap[dep[u]]++`；当被腾空的距离层
  `gap[dep[u]-1] == 0` 时令 `dep[S] = n + 1` 强制退出。
- 反向边配对（`i ^ 1`）规则同 Dinic：*每条边加完要立刻加它的反向边*。

*注意*：点编号从 $1$ 起；容量用 `long long`（`FLOW_INF = 2e16`）。若图较稠密、Dinic 常数大，
可优先用 ISAP 或 HLPP。
