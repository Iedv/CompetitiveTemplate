// (反)四边形不等式优化 DP · 1D/2D 分层 —— 每层分治 (Divide and Conquer per layer)
//
// 形式:   f[k][i] = opt_{ j<=i } ( f[k-1][j] + w(j, i) ),   1 <= k <= K, 1 <= i <= n。
//   状态二维(k 层, i 位置), 但转移只用"上一层", 故每层独立, 分别做分治优化。
//   常见的分区形  f[k][i] = min_{1<=j<=i} f[k-1][j-1] + w(j, i)
//   只需定义 W(j,i) := w(j+1,i)(成本函数左端点整体减 1)后传入即可;
//   此时模板里的决策 j 对应原式的 j-1。
//
// 决策域: 本模板扫描 j ∈ [ql, min(qr, i)]; 若要求 j<i, 请对 j>=i 返回 ±INF。
//
// 前提:   每层 opt(k,i) 关于 i 单调, 方向由参数 inc 指定
//   (最常用 min + 四边形不等式 => inc = true, 见 1D/1D 静态文件的证明与说明)。
//   基态 f[0][0] = 0, 其余 f[0][i] = ±INF (构造函数已设好)。
//
// 复杂度: O(K n log n) 次 w, O(K n) 空间。
//
// 用法:
//   auto w = [&](int j,int i) -> long long { return cost(j,i); };
//   QuadrangleLayered<long long, decltype(w)> dp(n, K, w, /*maximize=*/false, /*inc=*/true);
//   dp.run();                 // dp.f[k][i]
//   答案 = dp.f[K][n];

template <class T, class W>
struct QuadrangleLayered {
    int n, K;
    bool maximize, inc;
    T INF;
    W w;                                        // w(j, i) -> T
    std::vector<std::vector<T>> f;              // f[k][i], 0<=k<=K, 0<=i<=n
    std::vector<std::vector<int>> opt;          // opt[k][i]

    QuadrangleLayered(int _n, int _K, W _w, bool _maximize = false, bool _inc = true,
                      T _INF = std::numeric_limits<T>::max() / 4)
        : n(_n), K(_K), maximize(_maximize), inc(_inc), INF(_INF), w(_w) {
        f.assign(K + 1, std::vector<T>(n + 1, maximize ? -INF : INF));
        opt.assign(K + 1, std::vector<int>(n + 1, 0));
        f[0][0] = 0;                             // 基态: 0 个元素分 0 段代价为 0
    }

    T source(int k, int j) const { return f[k - 1][j]; }

    // 计算 f[k][l..r], 该层每个 i 的 opt 落在 [ql, qr]。
    void solve(int k, int l, int r, int ql, int qr) {
        if (l > r) return;
        int mid = (l + r) >> 1;
        int hi = std::min(qr, mid);      // 扫描 j ∈ [ql, mid]; 非法 j 由 w 返回 ±INF 跳过
        T best = maximize ? -INF : INF;
        int p = std::max(ql, 0);
        for (int j = ql; j <= hi; ++j) {
            T s = source(k, j);
            if (s >= INF / 2 || s <= -INF / 2) continue; // 上一层不可达
            T v = s + w(j, mid);
            if (v >= INF / 2 || v <= -INF / 2) continue; // 非法决策(w 返回 ±INF)
            bool better = maximize ? (v > best) : (v < best);
            if (better) best = v, p = j;
        }
        f[k][mid] = best;
        opt[k][mid] = p;
        if (inc) {
            solve(k, l, mid - 1, ql, p);
            solve(k, mid + 1, r, p, qr);
        } else {
            solve(k, l, mid - 1, p, qr);
            solve(k, mid + 1, r, ql, p);
        }
    }

    // 逐层推进。根决策范围默认 [0, n](若 j 从 1 开始可传 run(1, n))。
    void run(int ql = 0, int qr = -1) {
        if (qr < 0) qr = n;
        for (int k = 1; k <= K; ++k) solve(k, 1, n, ql, qr);
    }
};
