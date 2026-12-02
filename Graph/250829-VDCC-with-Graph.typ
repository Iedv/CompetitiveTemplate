//! title: 点双连通分量（VDCC / 割点 / 圆方树）
//! complexity: O(n + m)
//! tags: 图论, Tarjan, 点双, 割点, 圆方树
//! source: 模板（自写）

点双连通分量（VDCC，又叫块 / BCC）：无割点的极大子图。Tarjan 一次 DFS 用顶点栈弹出每个点双，
同时标出所有*割点* `cut[u]`。`compress` 可把「原图点 + 每个点双一个方点」组成*圆方树*
（block-forest / 圆方树）。

*建图与调用*：

```
VDCC dcc(n, m);             // n 个点、m 条无向边
while (m--) { int u, v; std::cin >> u >> v; dcc.adde(u, v); }
dcc.work();
// dcc.dcc_cnt              —— 点双个数
// dcc.cut[u]               —— u 是否为割点（1/0）
// dcc.dcc[i]               —— 第 i 个点双的点集（每个点双会把割点也包含进来）
Graph t; dcc.compress(&t);  // 圆方树：原点 1..n，方点 n+1..n+dcc_cnt
```

*实现要点*：
- 对 DFS 树的孩子 $v$，若 `low[v] >= dfn[u]`，则 $u$ 是割点，且从栈顶弹到 $v$（含 $u$）构成一个点双；
  根节点单独处理（子树数 $> 1$ 才是割点，见 `sub_cnt`）。
- 孤立点单独成为一个点双（`g[u].empty()` 分支）。

*注意*：
- `Graph` 用 `malloc` 预分配 `2m + 2` 条边，构造时必须传对*无向边数 m*。
- `adde` 忽略自环。
- 圆方树中，每个方点连接它那个点双里的所有原图点；点双之间的公共点必是割点。
