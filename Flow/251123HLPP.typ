//! title: HLPP 最高标号预流推进
//! complexity: O(V²√E)（一般图 O(V³)）
//! tags: 网络流, 最大流, 预流推进, 最高标号, gap 优化
//! source: 模板（自写）

HLPP（Highest-Label Preflow-Push）是预流推进家族里实践最快的实现：允许每个点暂时「存」多余流量
（超额流 `extra`），只把超额流量沿合法弧（$d(v) = d(u) - 1$）推进；当某点无处可推时把它*重标号*
（抬到 $min d(v) + 1$），并总是优先处理标号最高的溢出点。

*建图约定*：与 `Dinic`/`ISAP` 相同，`Graph<T>` 边权存 `{to, cap}`，`add` 只加单向边，反向边紧接着加：

```
Graph<std::pair<int, long long>> g(n);
g.add(u, {v, c});
g.add(v, {u, 0});
long long ans = Flow(g, S, T);
```

*流程*：
+ 先对*残量网络*（走 `w == 0` 的反向边）从汇点 $T$ 做 BFS 得到初始高度 `dep`（不可达记 $n+1$）；
+ 令 $d(S) = n$，并把源点每条出边的流量一次性推进（饱和出边），把有超额的点按其高度压入桶 `B[height]`；
+ 反复取出当前最高标号 $h$ 的溢出点：先 `push`（沿 $d(v)=d(u)-1$ 推流，必要时把新溢出的点入桶），
   若推完仍有超额则 `relabel`（用 gap 优化抬高标号）。

*实现要点*：
- 桶 `B` 用 `std::stack<int>` 数组按高度索引，`nowh` 维护当前非空最高层，均摊很快。
- `update_gap(pos, val)`：当某高度计数归零时，把所有 $d > "pos"$ 的点（除 $S,T$）直接抬到 $n+1$，即 gap 断层剪枝。
- 返回 `extra[T]`，即最大流。

*注意*：点从 $1$ 编号；容量 `long long`。HLPP 码量最大但最不容易被卡，Dinic 被卡时常作为替补。
