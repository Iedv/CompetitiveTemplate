# CompetitiveTemplate 模板检查报告

- 检查日期：2026-11-27
- 被检查目录：`CompetitiveTemplate/`
  - 检查阶段**未做任何修改**（当时 `git status` 干净）；
  - 检查后按需求修复了缺陷 1、3、4，并在缺陷 2 与「未验证」项写入 `README.md`（见文末「修复记录」）。
- 测试目录：`_template_check/`（与 `CompetitiveTemplate/` 同级，新建）
- 工具链：`g++ (Ubuntu 15.2.0) -std=c++20`，Python 3.14
- 方法：把每个模板片段放进可编译的测试壳里，针对每个模板写**随机对拍**（brute force）或**已知值比对**；对完整程序（自带 `main`）读取输入后与暴力解比对。

---

## 1. 结论速览

**通过验证**：
DSU、Fenwick、ModInt、XORBasis、Simpson、ConvexAndrew、DLX、Dinic、ISAP、HLPP、MPM、
manacher、SAM、AC、SuffixTree、静态半群线段树(251226)、PMU-RMQ-A(250826)、
FFT、NTT、JianglyPoly、VirtualTree、PBDS、HLD、DuSieve(杜教筛，P4213)、Counting_Primes、Min25(P5325)、exLucas、Lucas。

**确认存在缺陷**：

| # | 文件 | 缺陷 | 严重度 |
|---|------|------|--------|
| 1 | `SegTrees/251229SegTree-semigroup-dynamic.cpp` | `last()` 递归左右儿子写反 | 高（功能错误） |
| 2 | `SegTrees/251229SegTree-lazy-dynamic.cpp` | 同上 | 高 |
| 3 | `SegTrees/251231SegTree-lazy-dynamic.cpp` | 同上 | 高 |
| 4 | `SegTrees/251231SegTree-lazy-dynamic-init.cpp` | 同上；且 `first()/last()` 对“未初始化结点”用了 `e()` 而非 `policy.init()` | 高 |
| 5 | `SegTrees/260124SegTree-lazy.cpp` | `last()` 递归左右儿子写反 | 高 |
| 6 | `NumberTheory/260323DuSieve_P.cpp`（`DuSieveFixed`） | 记忆化失效（写进了局部变量，没写回缓存） | 中（答案对，会 TLE） |
| 7 | `SegTrees/SingleOperationTree_FULL.cpp` | `pull()` 使用未定义符号 `F`；`Min` 示例类型把 `2e16` 塞进 `int` 溢出 | 高（无法实例化） |
| 8 | `Geometry/251127ConvexAndrew.cpp`（`Point`） | 不能赋值/交换/排序（拷贝赋值被隐式删除） | 中（可用性） |

**使用注意（不算缺陷，但容易踩坑）**：
- `manacher` / `FFT` / `NTT` 的参数是 `auto`（按值传递），必须传**裸指针**（如 `d.data()`），传 `std::vector` 会静默丢弃结果。
- Flow 的 `Graph::add` 只加**一条有向边**，反向边要自己加：`g.add(u,{v,c}); g.add(v,{u,0});`。
- `CentroidDecomposition251027.cpp`、`260713AC.cpp`、`HLD.cpp`、`VirtualTree/251110VirtualTree.cpp` 都是**片段**，依赖外部上下文，不能单独编译。
- `Flow/MPM IS NOT CODED BY MYSELF` 是 0 字节空文件（备注）。

---

## 2. 缺陷详情

### 缺陷 1–5：线段树 `last()` 递归左右儿子写反

**现象**：查询“区间内最后一个满足 `f` 的位置”时返回错误结果（甚至负数之外的位置）。
`first()` 是正确的，`last()` 错。

**根因**：`last()` 往右子树走时用了**左**儿子，往左子树回退时用了**右**儿子，两个递归调用把 `ls/rs`（或 `p<<1 / p<<1|1`）写反了。

**具体位置（原始文件）**：

- `251229SegTree-semigroup-dynamic.cpp` 第 159、161 行：
  ```cpp
  long long res = last(ls[p], mid + 1, r, nl, nr, f); // 应为 rs[p]
  if (res == -1)
      res = last(rs[p], l, mid, nl, nr, f);           // 应为 ls[p]
  ```
- `251229SegTree-lazy-dynamic.cpp` 第 369、371 行：同上。
- `251231SegTree-lazy-dynamic.cpp` 第 238、240 行：同上。
- `251231SegTree-lazy-dynamic-init.cpp` 第 243、245 行：同上。
- `260124SegTree-lazy.cpp` 第 239、241 行：
  ```cpp
  long long res = last(p << 1, mid + 1, r, nl, nr, f);     // 应为 p<<1|1
  if (res == -1)
      res = last(p << 1 | 1, l, mid, nl, nr, f);           // 应为 p<<1
  ```

对比正确的 `251226SegTree-semigroup.cpp` 第 166、168 行（先右后左），可见是复制后写反。

**证据（随机对拍，200 组 × 200 次操作，取第一次失败）**：
```
t_seg_semigroup_dynamic  FAIL last it=0 q=2 l=11 r=16 thr=66 got=15 exp=-1
t_seg_lazy_dynamic_map   FAIL last it=0 q=22 l=3  r=13 thr=63 got=13 exp=9
t_seg_lazy_dynamic_policy FAIL MinPolicy last it=0 q=9 l=2 r=6 thr=725 got=6 exp=4
t_seg_lazy_static        FAIL MinPolicy static last it=0 q=1 l=14 r=16 thr=828 got=16 exp=15
```

**验证修复**：把上述 5 处左右儿子调正后，同一套随机对拍全部通过：
```
=== t_seg_semigroup_dynamic (patched) === SegTree-semigroup-dynamic (251229) OK
=== t_seg_lazy_dynamic_map  (patched) === SegTree-lazy-dynamic-map (251229) OK
=== t_seg_lazy_dynamic_policy(patched) === SegTree-lazy-dynamic policy (251231) OK
=== t_seg_lazy_dynamic_init (patched) === SegTree-lazy-dynamic-init (251231) OK
=== t_seg_lazy_static       (patched) === SegTree-lazy static (260124) OK
```

**最小修复**：把 `last()` 的两个递归调用改成“先 `rs`（右区间），再 `ls`（左区间）”。

---

### 缺陷 4b：`251231SegTree-lazy-dynamic-init.cpp` 的 `first()/last()` 对未初始化结点处理错误

该文件用 `policy.init(l,r)` 表示“未被写过的区间”的初始聚合值。但 `first()/last()` 在 `!p` 时用的是 `ds[0]`（构造时初始化成 `policy.e()`），而不是 `policy.init(...)`，并且这个判断排在 `f(ds[p])` 剪枝**之后**，所以未初始化区间会直接被判为不满足 `f`。

**位置**：`first()` 第 199–207 行、`last()` 第 230–238 行（原始文件）。

**证据**：
```
t_seg_lazy_dynamic_init FAIL MinPolicy init first it=0 q=3 l=5 r=22 thr=493 got=-1 exp=5
```

**修复思路**（已在 patched 版本验证）：
```cpp
if (l > nr || r < nl) return -1;
if (!p) {                                  // 提前处理未初始化结点
    long long lo = std::max(l, nl), hi = std::min(r, nr);
    return (f(policy.init(lo, hi)) ? lo : -1);   // last() 用 hi
}
if (nl <= l && r <= nr && !f(ds[p])) return -1;
...
```
（`query()` 里对 `!p` 的处理是正确的，可作参照。）

> 注：另外 4 个文件（非 init 版）不存在这个问题，因为未初始化结点本身就等于 `e()`。它们的 `first()` 也是正确的，只有 `last()` 错。

---

### 缺陷 6：`DuSieveFixed` 记忆化失效

文件 `NumberTheory/260323DuSieve_P.cpp`，`DuSieveFixed::query` 第 50–59 行：

```cpp
T k = get_mem(now_n);   // 拷贝了一份
if (k != -1) return k;
...
return k = res;         // 只写进了局部变量 k，缓存 memory 从未更新
```

后果：答案仍然正确（返回值是 `res`），但每个 `n` 都不会被缓存，规模一大就会严重超时。
（实际使用的 `DuSieve`（`map` 版）没问题，P4213 的 `solve()` 用的是 `DuSieve`。）

**证据**（`pre_f` 只放到 1000，查询 `n=200000`）：
```
phiSum(200000) got=12158598918 exp=12158598918
cache entry for n after query: NOT SET (bug: memoization broken)
```

**修复**：`return get_mem(now_n) = res;`（`get_mem` 返回 `T&`），或把第 50 行的 `T k` 改成 `T& k`。

---

### 缺陷 7：`SingleOperationTree_FULL.cpp`（半成品，无法实例化）

- 第 40 行 `ds[p] = F(ds[p << 1], ds[p << 1 | 1]);` 里的 `F` **未定义**（应是 `operator+` 或某个合并函数），一旦实例化 `SegTree<T>` 就编译失败：
  ```
  error: 'F' was not declared in this scope
  ```
- 第 5–17 行 `Min` 的 `val` 是 `int`，却用 `INF = 2e16` 初始化，整型溢出：
  ```
  warning: overflow in conversion from 'long long int' to 'int' changes value from 20000000000000000 to -545128448
  ```
- `apply()` / `push()` 是空的，`init()` 固定接收 `std::vector<int>`，整个类不完整。

---

### 缺陷 8：`Point` 无法赋值 / 交换 / 排序

`Geometry/251127ConvexAndrew.cpp`：

```cpp
Point(const Point& o) : x(o.x), y(o.y) {};       // 用户声明了拷贝构造
Point(const Point&& o) : x(o.x), y(o.y) {};      // 又声明了“移动构造”
```

因为存在用户声明的移动构造函数，编译器隐式生成的**拷贝赋值/移动赋值被定义为 deleted**，于是：

```cpp
P a(0,0); a = P(5,6);       // error: use of deleted operator=
std::swap(v[0], v[1]);      // error: no matching swap
std::sort(v.begin(), v.end(), cmp);  // 同样无法编译
```

`ConvexAndrew` 本身只用 `push_back` 和 `cross`，所以能跑通；但只要对 `vector<Point>` 做赋值/排序/交换就会挂。

**修复**：删除这两个用户自定义构造（让编译器生成），或显式补上：
```cpp
Point& operator=(const Point&) = default;
Point& operator=(Point&&) = default;
```

---

## 3. 通过验证的模板与测试方法

| 目录/文件 | 测试方法 | 结果 |
|---|---|---|
| `DSU/20251107DSU.cpp` | 与并查集暴力随机对拍 | OK |
| `Fenwick/250826Fenwick.cpp` | 前缀/区间和、带 `bias` 的构造函数，随机对拍 | OK |
| `Bitset/261128Bitset.cpp` | 单点 get/set/flip、区间 flip/set、count/count(l,r)、find_next/find_prev/find_first/find_last、64 位窗口 get_next/set_next/get_prev/set_prev、`& \| ^ ~ << >> == !=`、`operator[]`、to_string，与 `vector<int>` 随机对拍 4000 组；另与 J. String 原版 `bitset.cpp` 及独立暴力实现三方对拍 4000 组 | OK |
| `ModInt/251229ModInt-easy.cpp` | `+ - * / qp`，用 `__int128` 对拍 20 万组 | OK |
| `XORBasis/250919XORBasis.cpp` | `get_kth` / `lower_bound` 与“枚举所有子集异或并去重排序”对拍 | OK |
| `Integral/Simpson.cpp` | `x²/ sin / exp / 1/(1+x²)` 已知积分值 | OK（误差 < 1e-9） |
| `Geometry/251127ConvexAndrew.cpp` | 随机点集，凸包顶点集合与参考单调栈算法比对 | OK（`Point` 赋值问题另见 §2-8） |
| `DLX/250826DLX.cpp` | 随机精确覆盖，存在性 + 返回解合法性，暴力子集枚举对拍 | OK |
| `Flow/251113Dinic.cpp` | 随机图，与 Edmonds-Karp 对拍 2 万组 | OK |
| `Flow/251122ISAP.cpp` | 同上 | OK |
| `Flow/251123HLPP.cpp` | 同上 | OK |
| `Flow/251122MPM.cpp` | 同上 | OK |
| `String/250828manacher.cpp` | 奇数/偶数回文半径与暴力对拍 2 万组（用 `d.data()` 调用） | OK |
| `String/250816SAM.cpp` | 不同子串数、每个子串出现次数，与暴力对拍 2 万组 | OK |
| `String/260713AC.cpp` | 文本中出现的不同模式串个数，与暴力对拍 | OK |
| `String/SuffixTree.cpp` | 建树后对所有后缀/子串做匹配，与暴力对拍 5 千组 | OK |
| `SegTrees/251226SegTree-semigroup.cpp` | set/update/query/first/last 随机对拍 | OK |
| `SegTrees/250826-PMU-RMQ-A.cpp` | 点更新取 min、区间 min 查询，带 `bias` | OK |
| `Poly/FFT/250820FFT.cpp` | 卷积与暴力对拍 3 千组 | OK |
| `Poly/NTT/250820NTT.cpp` | 卷积（模 469762049）与暴力对拍 3 千组 | OK |
| `Poly/JianglyPoly.cpp` | mul/inv/log/exp/sqrt/pow/eval/mulT/BerlekampMassey/linearRecurrence/Comb | OK |
| `VirtualTree/251110VirtualTree.cpp` | 嵌入测试，与参考虚树（关键点 + 相邻 LCA）对拍 2 万组 | OK（要求关键点互异） |
| `BST/260712PBDS.cpp` | 6 种操作与 `multiset` 对拍 2000 组 | OK |
| `BST/260712DynamicArray.cpp` | 只测其 FHQ-Treap 的“插入并整体后移”结构，与 `std::map` 对拍 | Treap 结构 OK（整体 `solve()` 需原题题面才能验证输出语义） |
| `TreeDecomposition/HLD.cpp` | 端到端：随机无权树 + 路径加/路径和/子树加/子树和 与暴力对拍 3000 组（依赖 260124 线段树） | OK |
| `NumberTheory/260323DuSieve_P.cpp` | Luogu P4213：φ/μ 前缀和，与线性筛对拍 84 组 | OK（`DuSieveFixed` 另见 §2-6） |
| `NumberTheory/260319Min25.cpp` | Luogu P5325，与线性筛暴力对拍 65 组；n=1e6 也通过 | OK |
| `NumberTheory/260712exLucas.cpp` | 与 `math.comb(n,m)%mod` 对拍 2426 组（含合数模、大 n 小 m） | OK |
| `NumberTheory/260712Lucas.cpp` | 与 Lucas 定理暴力对拍 1500 组 | OK |
| `library/Counting_Primes.cpp` | π(n) 与筛法对拍；π(1e9)/π(1e10)/π(1e12)/π(1e15) 与已知值比对 | OK |
| `Graph/250829-EDCC-with-Graph.cpp` | 边双连通分量划分与「删桥后连通块」暴力对拍 8 千组 | OK |
| `Graph/250829-VDCC-with-Graph.cpp` | 点双连通分量 + 割点，与独立 Tarjan 参考实现比对 8 千组 | OK |
| `Graph/250829-UndirectedGraph-Vector.cpp`、`Graph/251112-Graph-ForStar.cpp`、`NumberTheory/260323DuSieve.cpp` | 语法编译检查 | OK |

> **补充（2026-11-28）**：新增手写 bitset 模板 `Bitset/261128Bitset.cpp`（小端位序、64 位分块）。
> 它覆盖单点/区间读写、`count`、`find_next/find_prev`、J. String 题用到的 64 位窗口
> `get_next/set_next/get_prev/set_prev`、按位运算与移位、`operator[]` 代理、`to_string` 等。
> 验证：`_template_check/t_bitset.cpp`（与 `vector<int>` 随机对拍 4000 组）与
> `_template_check/t_bitset_j.cpp`（把原版 `bitset.cpp`、模板、独立暴力实现三方按同一操作序列
> 对拍 4000 组）均通过；两者另在 `-fsanitize=address,undefined` 下通过。
> 用法提醒：J. String 那种「64 位窗口会写到末块填充位」的用法，应构造 `Bitset(size = 块数 * 64)`
> 后只读取有效前缀。

---

## 4. 未能独立验证的模板

| 文件 | 原因 |
|---|---|
| `TreeDecomposition/CentroidDecomposition251027.cpp` | 片段，依赖外部符号 `n, g, d, q, ans, m`，无法单独编译/对拍 |
| `SegTrees/SingleOperationTree_FULL.cpp` | 半成品（见 §2-7），无法实例化 |
| `BST/260712DynamicArray.cpp` 的 `solve()` | 是某道具体题目的解（row/col 染色），缺题面无法验证输出语义；其 Treap 底层结构已验证正确 |
| `Flow/MPM IS NOT CODED BY MYSELF` | 0 字节空文件（备注），非模板 |
| `*.md`、各 `README.md`、`great_plan.md`、`Naming Rule.txt`、`primes.md` | 文档，无代码 |

---

## 5. 其他观察（非阻塞）

1. **`auto` 按值传参**：`manacher/FFT/NTT` 的参数是 `auto`，设计上要求传裸指针。建议注释里写清楚，或改成 `auto&&` / 显式指针类型，避免误用 `std::vector` 导致“算了个寂寞”。
2. **Flow `Graph::add` 是单条有向边**：反向边需手动 `g.add(v,{u,0})`。若漏加，`i^1` 会把别的边当反向边，结果静默错误。建议加一个 `add_edge(u,v,c)` 封装。
3. **`Fenwick` / `250826-PMU-RMQ-A` 用 `malloc` 无析构**（内存泄漏；非平凡类型 `T` 不能用）。`PMU-RMQ-A` 提供了 `reset()`；`Fenwick` 没有。
4. **`Graph`（EDCC/VDCC 里的裸指针版）** 有 `~Graph()` 用 `free`，但一旦被拷贝会双重释放；不要拷贝。
5. **`Point::length()` 非 const**，`distance()` 在临时对象上调用它，能用但不规范。
6. **`260713AC.cpp`** 固定 `AC(1000001)`，插入总长超过容量会越界；属调用方责任。
7. **`Counting_Primes` / `Min25`** 用 `std::sqrt(n)`（double）算 `srn`，`n > 2^53` 时可能有 ±1 误差；本次测到 `1e15` 均正确，超大 `n` 需留意。

---

## 6. 复现方式

测试全部位于 `_template_check/`：

- 编译运行单个测试：`g++ -O2 -std=c++20 -o t_xxx t_xxx.cpp && ./t_xxx`
- Python 对拍：`python3 test_numtheory.py`、`test_exlucas_lucas.py`、`test_pbds.py`、`test_hld.py`
- 缺陷复现：`./t_seg_semigroup_dynamic` 等（原始版本会 `FAIL`）
- 修复验证：`./t_seg_*_patched`（`patched/` 下为改好的副本）
- 完整程序（读入 stdin）：`bin/counting_primes`、`bin/min25`、`bin/dusieve`、`bin/pbds`、`bin/hld`、`bin/exlucas`、`bin/lucas`
- bitset 模板测试：`./t_bitset`（与 `vector<int>` 对拍）、`./t_bitset_j`（与 J. String 原版 + 暴力三方对拍）

> 说明：所有测试均在 `_template_check/` 内进行。检查阶段未改动 `CompetitiveTemplate/`；随后按需求修复了缺陷 1、3、4。

---

## 7. 修复记录（检查后应用）

| 缺陷 | 文件 | 修改 |
|---|---|---|
| 1 | `SegTrees/251229SegTree-semigroup-dynamic.cpp` | `last()` 两个递归调用改为先右子树(rs)后左子树(ls) |
| 1 | `SegTrees/251229SegTree-lazy-dynamic.cpp` | 同上 |
| 1 | `SegTrees/251231SegTree-lazy-dynamic.cpp` | 同上 |
| 1 | `SegTrees/251231SegTree-lazy-dynamic-init.cpp` | 同上；并把 `first()/last()` 中 `!p` 的判断提前，改用 `policy.init(lo,hi)` |
| 1 | `SegTrees/260124SegTree-lazy.cpp` | `last()` 改为先 `p<<1|1` 后 `p<<1` |
| 3 | `NumberTheory/260323DuSieve_P.cpp` | `T k = get_mem(...)` → `T& k = get_mem(...)`，恢复记忆化 |
| 4 | `Geometry/251127ConvexAndrew.cpp` | 为 `Point` 补 `operator=(const Point&) = default;` 与 `operator=(Point&&) = default;` |
| 2 | `README.md` | 标注 `SingleOperationTree_FULL.cpp` 为半成品，并标注未验证项 |

**修复后回归验证**（对原始文件，而非 `patched/` 副本）：
```
t_seg_semigroup_dynamic          SegTree-semigroup-dynamic (251229) OK
t_seg_lazy_dynamic_map           SegTree-lazy-dynamic-map (251229) OK
t_seg_lazy_dynamic_policy        SegTree-lazy-dynamic policy (251231) OK
t_seg_lazy_dynamic_init          SegTree-lazy-dynamic-init (251231) OK
t_seg_lazy_static                SegTree-lazy static (260124) OK
t_dusieve_fixed                  DuSieveFixed values OK; memoization works
t_convex                         ConvexAndrew OK
compile_check/point_assign.cpp   point_assign compiles OK
python3 test_hld.py              HLD OK on 3000 cases
python3 test_numtheory.py        Counting_Primes / Min25 / DuSieve P4213 all OK
```
