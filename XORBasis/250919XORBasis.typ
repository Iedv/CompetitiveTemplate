//! title: 异或线性基（XOR Basis）
//! complexity: 插入 O(bit_size)，查询 O(bit_size)
//! tags: 线性基, 异或, 向量空间, 第 k 小, 秩
//! source: 模板（自写）

异或线性基：维护一组数的异或张成空间（一个 $F_2$ 上的向量空间），支持插入、求第 $k$ 小的可表示值、
求某个值的下界排名等。基中每个 `bit[i]` 的最高位是 $i$（高位优先消元）。

*用法*：

```
XORBasis<long long> b(62);     // bit_size 取位数上限（int 用 31，long long 用 62）
for (auto x : a) b.insert(x, 0);   // index 参数当前未使用，随便传
// b.size        —— 基的秩 rank，可表示的不同异或值共 2^rank 个
long long kth = b.get_kth(k);      // 第 k 小的可表示值（1-indexed；get_kth(1) == 0）
long long lb  = b.lower_bound(x);  // 可表示值中 < x 的个数 + 1（有序值域的 lower_bound 排名）
```

*语义*：
- `get_kth(k)`：把可表示值从小到大排列，返回第 $k$ 个（$k$ 从 $1$ 计，`get_kth(1) = 0` 即最小是 $0$）。
  `k == 0` 返回 `-1` 作为越界哨兵；`k` 合法范围 $1 .. 2^"size"$。
- `lower_bound(x)`：返回值域中第一个 $>= x$ 的可表示值的*名次*（$1$-indexed），
  等价于「$< x$ 的可表示值个数 $+ 1$」。配合 `get_kth` 可求第 $k$ 小、排名、最大异或等。

*注意*：
- `bit_size` 必须足够大以容纳所有数的最高位，否则高位被丢弃。
- `insert` 的第二个参数 `index` 在本版本中*未使用*（历史遗留），传任意值即可。
- 求「最大异或和」可直接在插入时贪心，或从高位到低位取 `bit[i]`（本模板未封装，注释里给出思路）。
- 若需要「严格第 $k$ 小」的标准线性基形态（每个基向量最高位唯一且被更高位消干净），
  注释中的 `refresh()` 提供了消元版本作为参考。
