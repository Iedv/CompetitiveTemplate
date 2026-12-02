//! title: PBDS 平衡树（__gnu_pbds::tree）
//! complexity: 单次操作 O(log n)
//! tags: 数据结构, PBDS, 平衡树, 名次树, ordered_set
//! source: 模板（完整程序）

GNU 扩展 `__gnu_pbds::tree` 实现的*名次树*（order-statistic tree），可当可重集用，
支持查排名、按排名查值、前驱/后继，代码极短。本文件是*完整程序*，演示 Luogu P3369 的六种操作。

*类型*：
```
typedef long long ll;
typedef std::pair<ll, ll> pii;   // (值, 唯一插入编号) —— 用编号区分重复元素
__gnu_pbds::tree<
    pii, __gnu_pbds::null_type, std::less<pii>,
    __gnu_pbds::rb_tree_tag,
    __gnu_pbds::tree_order_statistics_node_update
> ds;
```

*常用操作*（设元素写作 `MP(x, id)`，`id` 为插入时的唯一编号）：
+ 插入 $x$：`ds.insert(MP(x, id))`
+ 删除一个 $x$：`ds.erase(ds.lower_bound(MP(x, -1)))`
+ 查 $x$ 的排名：`ds.order_of_key(MP(x, -1)) + 1`
+ 查排名 $x$ 的值：`ds.find_by_order(x - 1) -> first`
+ 前驱（$< x$ 最大）：`std::prev(ds.lower_bound(MP(x, -1))) -> first`
+ 后继（$> x$ 最小）：`ds.upper_bound(MP(x + 1, -1)) -> first`

*注意*：
- 头文件：`#include <ext/pb_ds/assoc_container.hpp>` 与 `<ext/pb_ds/tree_policy.hpp>`。
- 因为 `tree` 是*不可重集合*，用 `pair<值, 唯一 id>` 来容纳重复元素；删除/排名时用哨兵 `-1`
  构造下界/上界。
- `find_by_order` 返回迭代器，越界行为未定义，注意 $x$ 的合法范围。
