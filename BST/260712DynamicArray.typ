//! title: FHQ-Treap 动态数组（按位置插入/查询）
//! complexity: 单次操作期望 O(log n)
//! tags: 数据结构, 平衡树, FHQ-Treap, 分裂合并, 动态数组
//! source: 模板 + 例题（部分依赖题面）

用无旋 Treap（FHQ-Treap）实现一个*动态数组*：支持在任意位置插入、按下标查询，位置变化用
子树 `tag`（懒加）维护。`node` 的 `val` 是「位置键」，`data` 是负载（`T`）。

*结构接口*：
- `Treap<T> t(MAXN)`：预分配 `MAXN` 个节点；
- `new_subtree(val, data)`：新建一个节点（位置 `val`、负载 `data`），返回下标；
- `split_val(p, x, r1, r2)`：按位置键 $x$ 分裂（`< x` 归 `r1`，`>= x` 归 `r2`）；
- `merge(p1, p2)`：合并两棵子树（按随机优先级 `hv`）；
- `find(p, x)`：查位置 `x` 的负载；
- `add(p)`：把整棵子树的位置键 $+1$（`val` 与 `tag` 同时加，用于插入后右半段整体后移）。

*插入位置 $x$（在 $x$ 处形成新位置 $x+1$）的标准写法*：

```
int r1, r2;
t.split_val(t.root, x, r1, r2);       // r1: 位置 < x；r2: 位置 >= x
int idx = t.new_subtree(x + 1, data); // 新元素占位置 x+1
t.add(r2);                            // r2 整体后移一格
t.root = t.merge(t.merge(r1, idx), r2);
```

*注意*：
- `push_up(p)` 目前为空（不维护子树大小），因为本例只用位置键定位，不需要 `sz`；
  若要做「按排名」操作需补全 `sz` 的维护。
- 文件底部的 `solve()` 是*具体例题*（用两个 Treap 分别维护行/列，读入操作 1/2/3），
  依赖题面语义，不能脱离题目单独使用；Treap 结构本身是通用的。
