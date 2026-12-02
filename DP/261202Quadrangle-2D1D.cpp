// 四边形不等式优化 DP · 2D/1D 区间合并 —— Knuth / Knuth-Yao 优化
//
// 形式:   f[l][r] = min_{ l <= k < r } ( f[l][k] + f[k+1][r] ) + w(l, r),  1 <= l < r <= n,
//         f[i][i] = 0。
//   即把 [l,r] 拆成 [l,k] 与 [k+1,r] 合并, 额外代价 w(l,r)。
//
// 条件(仅此一种方向; 区间合并不存在"反四边形不等式"的版本, 故不提供):
//   1) w 满足四边形不等式(QI, "交叉 <= 包含"):
//        a<=b<=c<=d  =>  w(a,c) + w(b,d) <= w(a,d) + w(b,c);
//   2) w 满足区间包含单调:  a<=b<=c<=d  =>  w(b,c) <= w(a,d)。
//   则 f 也满足 QI, 且最优决策满足  opt[l][r-1] <= opt[l][r] <= opt[l+1][r]。
//   于是第三层只需在 [opt[l][r-1], opt[l+1][r]] 内枚举 k, 总复杂度降到 O(n^2)。
//
// 复杂度: O(n^2) 时间, O(n^2) 空间。
//
// 用法:
//   auto w = [&](int l,int r) -> long long { return pre[r]-pre[l-1]; };  // 石子合并
//   QuadrangleKnuth<long long, decltype(w)> dp(n, w);
//   dp.run();
//   // 答案 = dp.f[1][n]

template <class T, class W>
struct QuadrangleKnuth {
    int n;
    T INF;
    W w;                              // w(l, r)
    std::vector<std::vector<T>> f;    // f[l][r]
    std::vector<std::vector<int>> opt; // opt[l][r]

    QuadrangleKnuth(int _n, W _w, T _INF = std::numeric_limits<T>::max() / 4)
        : n(_n), INF(_INF), w(_w) {
        f.assign(n + 2, std::vector<T>(n + 2, INF));
        opt.assign(n + 2, std::vector<int>(n + 2, 0));
    }

    void run() {
        for (int i = 1; i <= n; ++i) {
            f[i][i] = 0;      // 长度 1 无需合并
            opt[i][i] = i;    // 供 len=2 时取决策范围 [opt[l][l], opt[l+1][l+1]]
        }
        for (int len = 2; len <= n; ++len) {
            for (int l = 1, r = len; r <= n; ++l, ++r) {
                int kl = opt[l][r - 1];
                int kr = opt[l + 1][r];
                if (kl < l) kl = l;
                if (kr > r - 1) kr = r - 1;
                T best = INF;
                int bk = kl;
                for (int k = kl; k <= kr; ++k) {
                    T v = f[l][k] + f[k + 1][r];
                    if (v < best) best = v, bk = k;
                }
                f[l][r] = best + w(l, r);
                opt[l][r] = bk;
            }
        }
    }
};
