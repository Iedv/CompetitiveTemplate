// (反)四边形不等式优化 DP · 1D/1D 静态 —— 分治 (Divide and Conquer)
//
// 形式:   f[i] = opt_{ j<=i } ( g[j] + w(j, i) ),   1 <= i <= n。
//   其中 g 是"已知"数组, 与待求的 f 无关(右端不依赖本层的 f), 所以所有 f[i] 可离线求出。
//   分治把决策的枚举总量从 O(n^2) 降到 O(n log n)。
//   (若右端用到 f 自己, 请用 1D/1D 动态的二分队列。)
//
// 决策域: 本模板扫描 j ∈ [ql, min(qr, i)], 即允许 j = i。
//   若你的转移要求 j < i, 请在 w 中对 j >= i 返回 ±INF(模板会跳过这些候选, 见下)。
//
// 前提:   最优决策 opt(i) 关于 i 单调, 方向由参数 inc 指定(非降 true / 非增 false)。
//   四边形不等式(QI, "交叉 <= 包含")  : a<=b<=c<=d 时 w(a,c)+w(b,d) <= w(a,d)+w(b,c)。
//   反四边形不等式(anti, "交叉 >= 包含"): 同序时 w(a,c)+w(b,d) >= w(a,d)+w(b,c)。
//   * min + QI   =>  opt 非降, inc = true     (最常用; 见文末证明)
//   * max + anti =>  opt 非降, inc = true     (上面取反即得)
//   * min + anti 或 max + QI => 方向相反(inc = false), 但在 j<i 的三角决策域上
//     未必严格成立, 用前请先打表确认方向。模板不替调用者判断方向。
//
// 非法决策: w(j,i) 对非法/不可达的 j 应返回 ±INF(取 min 用 +INF, 取 max 用 -INF);
//   模板按 |g[j] + w(j,i)| >= INF/2 跳过这些候选。
//
// 复杂度: O(n log n) 次 w 求值, O(n) 空间。
//
// 用法:
//   auto w = [&](int j,int i) -> long long { long long d = pref[i]-pref[j]; return d*d; };
//   QuadrangleDivideConquer<long long, decltype(w)> dp(n, w, /*maximize=*/false, /*inc=*/true);
//   dp.g = g;          // 决策 j 的已知基态(不设则全 0)
//   dp.run();          // 填 dp.f[1..n], 根决策域默认 [0, n]
//   dp.run(1, n);      // 也可指定根决策域(如分区形决策从 1 起)
//
// 证明(min + QI => opt 非降):
//   反设 i < i' 且 opt(i)=q > p=opt(i'), 则 p < q < i < i'。
//   由最优性 g[q]+w(q,i) <= g[p]+w(p,i) 与 g[p]+w(p,i') <= g[q]+w(q,i'), 相加得
//       w(q,i) + w(p,i') <= w(p,i) + w(q,i')。                 ...(★)
//   对 (p,q,i,i') 用 QI: w(p,i)+w(q,i') <= w(p,i')+w(q,i) = w(q,i)+w(p,i')。 ...(QI)
//   (★) 与 (QI) 夹逼得等号, 与严格不等矛盾。故 opt 非降。

template <class T, class W>
struct QuadrangleDivideConquer {
    int n;
    bool maximize;      // true: 取 max; false: 取 min
    bool inc;           // opt 是否随 i 非降 (min+QI 取 true)
    T INF;
    W w;                // w(j, i) -> T (不含 g)
    std::vector<T> f;   // f[1..n]
    std::vector<T> g;   // g[j], 默认全 0
    std::vector<int> opt;// opt[1..n]

    QuadrangleDivideConquer(int _n, W _w, bool _maximize = false, bool _inc = true,
                            T _INF = std::numeric_limits<T>::max() / 4)
        : n(_n), maximize(_maximize), inc(_inc), INF(_INF), w(_w) {
        f.assign(n + 1, INF);
        g.assign(n + 1, 0);
        opt.assign(n + 1, 0);
    }

    // 结果是否"更好": a 比 b 好?
    bool better(T a, T b) const { return maximize ? a > b : a < b; }

    // 计算 f[l..r], 已知这里每个 i 的 opt(i) 落在 [ql, qr] 内。
    void solve(int l, int r, int ql, int qr) {
        if (l > r) return;
        int mid = (l + r) >> 1;
        int hi = std::min(qr, mid);      // 扫描 j ∈ [ql, mid](允许 j=i); 非法 j 由 w 返回 ±INF 跳过
        T best = maximize ? -INF : INF;
        int p = std::max(ql, 0);
        for (int j = ql; j <= hi; ++j) {
            T v = g[j] + w(j, mid);
            if (v >= INF / 2 || v <= -INF / 2) continue;   // 非法/不可达决策(w 返回 ±INF)
            if (better(v, best)) best = v, p = j;
        }
        f[mid] = best;
        opt[mid] = p;
        // 由决策单调性收缩两侧决策范围。
        if (inc) {
            solve(l, mid - 1, ql, p);
            solve(mid + 1, r, p, qr);
        } else {
            solve(l, mid - 1, p, qr);
            solve(mid + 1, r, ql, p);
        }
    }

    // 根决策范围默认为 [0, n]; 如需从 1 开始(如 f[i]=min_{1<=j<=i} g[j-1]+w(j,i)) 则传 run(1, n)。
    void run(int ql = 0, int qr = -1) {
        if (qr < 0) qr = n;
        std::fill(f.begin(), f.end(), maximize ? -INF : INF);
        solve(1, n, ql, qr);
    }
};
