//! title: exLucas（模任意数的组合数）
//! complexity: 预处理 O(Mod)；单次询问 O(log n · log Mod)
//! tags: 数论, 组合数, exLucas, CRT, 素数幂
//! source: 模板（自写）

exLucas 把模数 $"Mod"$ 分解成素数幂 $p_1^(a_1) ⋯ p_k^(a_k)$，分别在每个 $p^a$ 下求 $binom(n, m)$，
再用*中国剩余定理*合并。可处理*模数不是素数*的组合数问题（如 $"Mod" = 999911659$）。

*用法*：

```
exLucas C(MOD);          // 构造时对 MOD 试除分解，O(sqrt(MOD))
i64 v = C(n, m);         // binom(n, m) mod MOD
```

*内部组件（也可单独使用）*：
- `qp(a, b, m)`：快速幂；`exgcd(x, y, a, b)` / `inv(x, m)`：扩展欧几里得与逆元。
- `CRT(n, a, b)`：给定两两互素的模数 `a[0..n-1]` 与余数 `b[]`，返回最小非负解（用 `__int128` 防溢出）。
- `BinomModPrimePower`：在 $p^a$ 下计算 $binom(n, m)$。构造时预处理长度 $p^a$ 的前缀积表 `f`；
  `operator()(n, m)` 用 Legendre 公式算 $p$ 的指数 `c = ν_p(n) - ν_p(n-m) - ν_p(m)`，
  若 $c >= a$ 直接返回 $0$，否则把阶乘中的 $p$ 因子剥离后求值再乘回 $p^c$。

*注意*：
- 构造 `exLucas(mod)` 会试除到 $sqrt(mod)$，$mod$ 很大且为素数时这一步是瓶颈。
- `fact` 中对 $p = 2, a = 1/2$ 有专门的符号处理（`is_neg`）。
- `CRT` 依赖各 $p_i^(a_i)$ 两两互素——这里天然满足。
- 若要模数固定、询问很多，构造一次 `exLucas` 复用即可。
