//! title: 自适应 Simpson 积分
//! complexity: 约 O(#函数求值)，与函数光滑度有关
//! tags: 数值算法, 积分, Simpson, 自适应
//! source: 模板（自写）

自适应 Simpson：递归地把区间二分，用 Simpson 公式
$integral_a^b f = (b-a)/6 ( f(a) + 4 f((a+b)/2) + f(b) )$
估计，若「两半之和」与「整段结果」相差足够小就返回，否则继续细分。适用于被积函数光滑、能给出
精度不高的定积分（如凸多边形面积、几何期望等）的题目。

*用法*：

```
double f(double x) { /* ... */ }
double I = simpson(f, 0.0, 1.0);      // 对 f 在 [0,1] 积分，返回 double
```

`simpson(f, L, R)` 的返回类型取自 `L, R` 的类型（`T`），`f` 需能接受 `T` 并返回可参与运算的值。

*注意*：
- 常量 `SIMPSON_EPS = 1e-9`、`SIMPSON_MIN_DEPTH = 15` 是 `static constexpr T`。
- 入口调用 `work(work, L, R, 0, 0)` 的初始 `res = 0`，因此在*达到最小深度 15 之前不会提前返回*，
  即至少细分到 $2^15$ 段，此后才真正自适应。求值次数可观，但换来对不光滑函数的稳健性；
  若函数很光滑想省时间，可调小 `SIMPSON_MIN_DEPTH`。
- 被积函数在区间内不要有奇点；有奇点时应拆区间或换方法。
