//! title: AC 自动机
//! complexity: O(Σ 总长) 建机，O(|文本| × 失败链)
//! tags: 字符串, AC 自动机, Trie, fail 树, 多模式匹配
//! source: 模板（自写，完整程序）

AC 自动机：在 Trie 上加上 fail 指针（失配边），用于多模式串匹配。本文件是*完整程序*：
读入 $n$ 个模式串与一个文本串，输出模式串在文本中出现的*种数*（每个模式串只计一次）。

*用法*：

```
AC ac(NODE_MAX);          // 预估总节点数上限
for (auto& p : patterns) ac.insert(p);
ac.build();
int hits = ac.work(text); // 文本在 ac 上跑一遍
```

*实现要点*：
- 字符集固定为 *小写字母 26*（`std::array<int,26>` 转移）。
- `build()` 用 BFS 构造 fail，并把「不存在的转移」直接补成 `trie[fail[u]][ch]`（Trie 图化），
  于是 `work` 里每步都能 $O(1)$ 转移——注意这会使 `trie` 不再是纯 Trie。
- `work()` 沿 fail 链累加 `is_end[j]`，命中后把 `is_end[j] = -1` 并 `break`，
  保证同一个模式串*不重复计数*（这也是「种数」语义的来源）。

*注意/坑*：
- `AC(_n)` 需给足够大的节点数上限，否则 `insert` 会越界。
- 若要统计出现*次数*（不去重），删掉 `is_end[j] = -1` 与那句 `break` 即可；若要避免链上重复走，
  再用拓扑/树上前缀和优化到 $O(|"text"|)$。
- 若要把「出现次数」按 fail 树子树求和，应在 `build` 后建 fail 树统计，而不是在匹配时暴力爬链。
