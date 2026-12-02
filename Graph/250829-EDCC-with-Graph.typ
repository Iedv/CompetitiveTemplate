//! title: 边双连通分量（EDCC / 2-边连通分量）
//! complexity: O(n + m)
//! tags: 图论, Tarjan, 边双, 桥, 桥树
//! source: 模板（自写）

边双连通分量（EDCC）：去掉任意一条边后仍连通的极大点集。等价地，把所有桥删掉后每个连通块就是一个 EDCC。
Tarjan 一次 DFS 即可求出，并可用 `compress` 把每个 EDCC 缩成一个点，得到一棵「桥树」。

*建图与调用*：

```
DCC dcc(n, m);              // n 个点、m 条无向边
while (m--) { int u, v; std::cin >> u >> v; dcc.adde(u, v); }
dcc.work();
// dcc.dcc_cnt              —— EDCC 个数
// dcc.clr[u]               —— 点 u 所属的 EDCC 编号（1 .. dcc_cnt）
// dcc.dcc[i]               —— 第 i 个 EDCC 的点集
Graph t; dcc.compress(&t);  // 桥树：点 1..dcc_cnt，边为原图的桥
```

*实现要点*：
- `link_cnt` 用来「只跳过一条」连向父亲的树边，从而正确处理*重边*（两条平行边不构成桥，因此不会被误割）。
- 顶点栈 `stx` 在回溯时弹出一个 EDCC；`clr[v]` 兼作「是否已归入某个分量」的标记，
  只有尚未归类的已访问点才作为返祖边更新 `low`。

*注意*：
- `Graph` 用 `malloc` 预分配 `2m + 2` 条边，所以构造时*必须传对边数 m*；`add` 会同时加双向边。
- `adde` 会忽略自环 `u == v`。
- 点编号从 $1$ 起。`compress` 生成的桥树边数是 `dcc_cnt - 1`（连通图情形）。
