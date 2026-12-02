//! title: 手写 bitset（小端位序）
//! complexity: 单比特 O(1)；区间翻转/赋值/计数 O(n/64)
//! tags: 位运算, bitset, 位图, popcount, 位窗口
//! source: 模板（自写）

手搓的定长 bitset，比 `std::bitset` 灵活（支持区间操作、`find_next/prev`、64 位窗口读写），
常用来做「按位并行」的 DP / 集合运算。

*存储与裁剪*：位 $x$ 存在 `(ds[x >> 6] >> (x & 63)) & 1`；所有操作都裁剪到合法范围 $[0, "size")$，
$>= "size"$ 的位恒为 $0$。（小端：块内低位对应更小的位置。）

*常用接口（示例）*：
```
Bitset bs(n);
bs.set(i);                    // 置位；bs.reset(i) 清位；bs.flip(i) 取反
bs.flip(l, r);                // 翻转闭区间 [l, r]
bs.set(l, r, v);              // 区间赋值
bs[i] = true;                 // 代理对象，支持 bs[i].flip()、if (bs[i]) ...
int p = bs.find_next(x, 1);   // 第一个 >= x 且值为 1 的位置；无则返回 size
int q = bs.find_prev(x, 0);   // 最后一个 <= x 且值为 0 的位置；无则返回 -1
u64 w = bs.get_next(x);       // w 的第 i 位 == 原 bitset 的第 (x + i) 位，0 <= i < 64
bs.set_next(x, w);            // 从 x 起写入一个 64 位窗口
int c = bs.count(l, r);       // 区间内 1 的个数
```

*注意*：
- 若用作「二进制计数器」之类会让 64 位窗口溢出到最后一个块 padding 的算法，请按
  $"size" = "blocks" * 64$ 构造，再只读取有意义的前缀。
- 位运算（`& | ^ ~ << >>`）要求两个 bitset *size 相同*；`~`/移位后会自动裁剪 padding。
- `find_prev` 的默认 $v$ 等参数都支持省略；内部用 `__builtin_ctzll / clzll / popcountll`。
