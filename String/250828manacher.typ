//! title: Manacher 回文半径
//! complexity: O(n)
//! tags: 字符串, 回文, Manacher, 回文半径
//! source: 模板（自写）

Manacher 线性求每个中心的最长回文半径。函数用同一个接口同时处理*奇回文*与*偶回文*
（由 `is_odd` 选择）。

*用法*：

```
std::string s;                        // 0-index
int n = s.size();
std::vector<int> odd(n), even(n);
manacher(s.data(), odd.data(), n, true);    // 奇回文：中心在 s[i]
manacher(s.data(), even.data(), n, false);  // 偶回文：中心在 s[i] 与 s[i+1] 之间
```

*`d[i]` 的含义*：
- 奇回文（`is_odd = true`）：以 $i$ 为中心的最长奇回文为 $[i - d[i] + 1, i + d[i] - 1]$，长度 $2 d[i] - 1$；
  即 $d[i]$ 是「半径层数」，最小为 $1$。
- 偶回文（`is_odd = false`）：中心在 $i, i+1$ 之间的最长偶回文为 $[i - d[i] + 1, i + d[i]]$，长度 $2 d[i]$；
  可为 $0$。

*重要提醒（参数是 `auto`，按值传递）*：
- 第三个参数 `size` 是字符串长度；`str`、`d` 都是 `auto` *按值*，所以*必须传裸指针*
  （`s.data()` / `d.data()`）。若直接传 `std::vector<int>`，`d` 会是副本，结果写不回去。
- 字符串下标从 $0$ 开始。
