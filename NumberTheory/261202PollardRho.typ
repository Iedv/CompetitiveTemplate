//! title: Miller–Rabin 素性测试 + Pollard–Rho 分解
//! complexity: 期望 O(n^{1/4}) per 因子
//! tags: 数论, 素性测试, 分解质因数, Miller-Rabin, Pollard-Rho
//! source: 模板（自写）

- `mr(x)`：Miller–Rabin 素性测试。用确定的 12 个底数 `{2, 3, 5, ..., 37}`，
  在 $x < 3.3 times 10^24$ 范围内*无假阳性*（deterministic）。
- `factor(a, d)`：把 $a$ 分解质因数，*按重数*把每个素因子压入 `d`（无序，可能重复）。
  内部不断用 Pollard–Rho 找一个非平凡因子再递归。
- `get_factor`：Pollard–Rho 的 Brent 变体（每次批量 $128$ 步再取 gcd，并处理 $g = a$ 的回退）。
- `modmul`：用 `long double` 做 $O(1)$ 的 64 位取模乘法，避免 `__int128`（更快）。

*用法*：

```
std::vector<i64> d;
factor(n, d);                     // n >= 1
std::sort(d.begin(), d.end());
// d 的乘积 == n；元素均为素数（可再合并成 {素因子: 幂次}）
```

*注意*：
- 需要 `using i64 = long long; using u64 = unsigned long long;`。
- `rng` 用 `time(0)` 播种；若要可复现，改成固定种子。
- `factor` 对 `a <= 1` 直接返回空；对素数会直接收入 `d`。
- `modmul` 依赖 80 位浮点精度，适用于 $m < 2^63$。
