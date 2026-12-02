//! title: Lucas 定理（模素数的组合数）
//! complexity: 预处理 O(p)，单次询问 O(log_p n)
//! tags: 数论, 组合数, Lucas, 模素数
//! source: 模板（自写）

Lucas 定理：对素数 $p$，把 $n, m$ 写成 $p$ 进制，有
$binom(n, m) = product_i binom(n_i, m_i) (mod p)$。
适用于*模数 $p$ 为素数且较小*（一般 $p <= 10^6$）而 $n, m$ 很大的场景。

*用法*：先对 $[0, p)$ 预处理阶乘 `frac[]` 与阶乘逆元 `ifrac[]`，再调用：

```
// 预处理（mod 为素数）：
frac[0] = ifrac[0] = 1;
for (int i = 1; i < mod; i++) frac[i] = frac[i-1] * i % mod;
ifrac[mod-1] = qp(frac[mod-1], mod-2, mod);
for (int i = mod-1; i >= 1; i--) ifrac[i-1] = ifrac[i] * i % mod;

i64 ans = Lucas(Lucas, n, m, mod);   // binom(n, m) mod mod
```

*注意*：
- `Binom(n, m, mod)` 直接用 `frac/ifrac` 算 $binom(n mod p, m mod p)$，要求 $n, m < p$。
- 两个都是 lambda；`Lucas` 递归捕获了 `Binom`，调用时用 `Lucas(Lucas, ...)` 自引用。
- 只对*素数模*成立。若模数不是素数（如 $p^k$ 或合数），用 `exLucas`。
