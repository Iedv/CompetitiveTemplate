//! title: 后缀自动机（SAM）
//! complexity: O(n log Σ)（用 std::map 存转移）
//! tags: 字符串, 后缀自动机, endpos, 子串
//! source: 模板（自写）

后缀自动机：$O(n)$ 个状态、$O(n)$ 条转移，识别字符串所有后缀的最小 DFA。可求子串种类、出现次数、
不同子串的权值和（按 `len` 转移）、最长公共子串等。

*用法*：

```
SAM<char> sam(s.size());          // size 必须是字符串长度
for (char ch : s) sam.extend(ch);
sam.build_parent_tree();
// 此后 st[i].cnt == 状态 i 对应 endpos 集合的大小（= 该状态子串的出现次数）
// 状态 0 是根（空串），st[i].len 为该状态最长子串长度，st[i].link 为后缀链接
```

*实现要点*：
- 用 `std::map<T, int>` 存转移，字符集可以是任意可比较类型（`char`、`int` 等），代价是 $log$ 因子。
- `extend(c)` 做标准的三步（走链加转移、分裂克隆、改 `link`），并给新点 `cnt = 1`。
- `build_parent_tree()` 按 `link` 建树后 DFS 回溯累加 `cnt`，得到每个状态的 `endpos` 大小。
  （根节点 `cnt` 会累加成整串长度。）

*注意*：
- 构造函数需传入*字符串长度* `size`，内部按 `2 * size + 5` 开状态数组；若长度估错会越界。
- 想统计「子串个数」：$sum_i ("len"_i - "len"_("link"_i))$。
- 多串建「广义 SAM」时，需额外处理插入到其它串的分支（本模板只处理单串）。
