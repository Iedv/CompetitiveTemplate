//! title: Dinic 最大流
//! complexity: O(V²E)，单位容量二分图 O(E√V)
//! tags: 网络流, 最大流, 分层图, 阻塞流
//! source: 模板（自写）

Dinic 用「分层图 + 多路增广（阻塞流）」，每次 BFS 按到源点的距离分层，再在 DAG 上一次性推尽可能多的流，是本模板库中默认的最大流实现。

*建图约定*：`Graph<T>` 的边权 `T` 存的是「终点 + 容量」，本文件里取 `T = std::pair<int, long long>`，即 `{to, cap}`。
`add(u, e)` 只加一条有向边，*反向边必须手动加*：

```
Graph<std::pair<int, long long>> g(n);
g.add(u, {v, c});
g.add(v, {u, 0});        // 反向边，容量 0
long long ans = Flow(g, S, T);
```

*实现要点*：
- `bfs()` 求层次 `dep`，同时把当前弧 `cur` 复位到邻接表头；
- `dfs(u, flow)` 沿 `dep[v] == dep[u] + 1` 的边多路增广，用当前弧优化避免重复扫描；
- 反复 `while (bfs()) ans += dfs(S, INF)`，直到汇点不可达。

*注意*：
- 依赖「一条正向边紧跟其后插入反向边」的配对关系（`i ^ 1` 取反向边），所以*每加一条边后要立刻加它的反向边*，不能插入其它边。
- 点的编号从 $1$ 开始，`resize(n)` 内部会开 `n + 1` 个桶。
- 边权用 `long long`；若流量不超过 `int` 范围也可改成 `int` 省常数。
