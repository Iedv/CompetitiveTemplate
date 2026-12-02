//! title: 重链剖分（HLD）+ 线段树维护路径/子树
//! complexity: 预处理 O(n)，单次路径/子树操作 O(log² n)
//! tags: 图论, 树链剖分, HLD, 线段树, 子树
//! source: 模板（依赖 SegTree，非独立程序）

重链剖分把树按「重儿子」剖成若干条链，使任意点到根的路径只有 $O(log n)$ 段链；配合线段树即可
维护*路径*与*子树*的区间操作。本文件是*依赖外部符号的 `solve()` 片段*，不是独立结构体。

*外部依赖*：
- `SegTree<Policy>`：懒标记线段树（见 `SegTrees/`，*已被 `noprint.txt` 排除*，不在本文档收录）。
  本文件里 `Policy` 是「区间加、区间和」，需 `T = i64`、`H = i64`，提供 `op/map/comp/e/set`。
- `i64`、以及整体读入格式（`n, m, root, MOD` + 点权 + 边 + $m$ 个操作）。

*关键数组*（下标从 $1$）：
- `dfn[u] / rdfn[]`：DFS 序及逆映射；
- `sz[u]`：子树大小；`dep[u]`：深度；`up[u]`：父亲；
- `top[u]`：所在重链的链顶；
- `lst[u]`：子树在 DFS 序上的右端点，子树就是区间 `[dfn[u], lst[u]]`。

*建树两步*：
+ `dfs1` 求 `sz/dep`；再把每个点的邻接表*按 `sz` 从大到小排序*（重儿子排最前）。
+ `dfs2` 依次编号 `dfn`，并给「第一个孩子」继承 `top[u]`（重链），其余孩子开新链 `top[v]=v`。

*操作*：
- `UpdatePath(x,y,z)` / `QueryPath(x,y)`：`while (top[x]!=top[y])` 让链顶更深的先跳，区间操作
  `[dfn[top[x]], dfn[x]]`，再 `x = up[top[x]]`；最后处理同一链内的 `[dfn[y], dfn[x]]`。
- `UpdateSubtree(x,z)` / `QuerySubtree(x)`：直接对 `[dfn[x], lst[x]]` 操作。

*注意*：点权先按 `rdfn` 重排成序列再建线段树；根的父亲记 $0$，`dep[0]=0`。
