// (反)四边形不等式优化 DP · 1D/1D 动态 —— 在线算法(二分队列 / 二分栈)
//
// 形式:   f[i] = opt_{ j } ( base[j] + w(j, i) ),   1 <= i <= n。
//   在线算法按 i 递增扫描, 决策随扫描逐个加入; 适合 w 只能在线算、或决策集受限的场合。
//
//   QuadrangleMonotoneQueue —— opt 非降; 决策 j 只对状态 x > j 生效(先查询后加入)
//       自己转移:  base[j] = f[j]      (self_ref = true , f[0] = 0)
//       静态    :  base[j] = g[j]      (self_ref = false)
//   QuadrangleMonotoneStack —— opt 非增; 决策 j 对状态 x >= j 生效(先加入后查询)
//       自己转移:  base[j] = f[j-1]    (self_ref = true , 分区形, f[0] = 0)
//       静态    :  base[j] = g[j]      (self_ref = false)
//   取 min + 四边形不等式, 或取 max + 反四边形不等式, 都归结为 opt 非降 -> 用队列。
//
// 退化提醒: 对"自己转移 + 决策集为全部 j < i"的三角形, opt 只可能非降:
//   因为 opt(1)=0, 若 opt 非增则归纳得 opt(2)=opt(3)=...=0。故这种形状没有"反"(非增)版本。
//   opt 非增只出现在下面两类:
//     * 静态 base;
//     * 分区形自己转移 f[i] = opt_{1<=j<=i} f[j-1] + w(j,i)
//       (典型 [JSOI2011] 柠檬 P5504, 再配合"只在同色决策间插入"限缩决策集)。
//
// 复杂度: O(n log n) 次 w, O(n) 空间。
//
// 用法(队列 · 自己转移, 诗人小G 型):
//   auto w = [&](int j,int i) -> long long { long long d = pref[i]-pref[j]; return d*d; };
//   QuadrangleMonotoneQueue<long long, decltype(w)> q(n, w, /*maximize=*/false, /*self_ref=*/true);
//   q.run();                       // q.f[1..n]
//
// 用法(栈 · 分区自己转移):  f[i] = max_{1<=j<=i} f[j-1] + w(j,i)
//   QuadrangleMonotoneStack<long long, decltype(w)> st(n, w, /*maximize=*/true, /*self_ref=*/true);
//   st.run();                      // st.f[1..n]

template <class T, class W>
struct QuadrangleMonotoneQueue {
    int n;
    bool maximize, self_ref;
    T INF;
    W w;                        // w(j, i)
    std::vector<T> f, g;        // self_ref: 用 f[j]; 否则用 g[j]
    std::vector<int> opt;
    std::vector<int> J, L, R;
    int head = 0, tail = 0;

    QuadrangleMonotoneQueue(int _n, W _w, bool _maximize = false, bool _self_ref = true,
                            T _INF = std::numeric_limits<T>::max() / 4)
        : n(_n), maximize(_maximize), self_ref(_self_ref), INF(_INF), w(_w) {
        f.assign(n + 1, maximize ? -INF : INF);
        g.assign(n + 1, 0);
        opt.assign(n + 1, 0);
        J.assign(n + 2, 0);
        L.assign(n + 2, 0);
        R.assign(n + 2, 0);
    }

    T cand(int j, int x) {
        T base = self_ref ? f[j] : g[j];
        if (base >= INF / 2 || base <= -INF / 2) return maximize ? -INF : INF;
        return base + w(j, x);
    }
    bool atleast(T a, T b) const { return maximize ? a >= b : a <= b; }

    void run() {
        if (self_ref) f[0] = 0;
        head = tail = 0;
        J[tail] = 0; L[tail] = 1; R[tail] = n; ++tail;   // 初始决策 0
        for (int i = 1; i <= n; ++i) {
            while (head < tail && R[head] < i) ++head;
            int j = J[head];
            f[i] = cand(j, i);
            opt[i] = j;
            int p = n + 1;
            while (head < tail) {
                int b = J[tail - 1], l = L[tail - 1], r = R[tail - 1];
                int lo = std::max(l, i + 1);   // 决策 i 只对状态 x > i 生效
                if (lo > r) break;
                if (atleast(cand(i, lo), cand(b, lo))) { p = lo; --tail; }
                else {
                    int x = lo, y = r, pos = r + 1;
                    while (x <= y) {
                        int m = (x + y) >> 1;
                        if (atleast(cand(i, m), cand(b, m))) pos = m, y = m - 1;
                        else x = m + 1;
                    }
                    if (pos <= r) { R[tail - 1] = pos - 1; p = pos; }
                    break;
                }
            }
            if (p <= n) { J[tail] = i; L[tail] = p; R[tail] = n; ++tail; }
        }
    }
};

// ===================== 二分栈: opt 非增 (支持自己转移 / 静态 base, 决策 j <= i) =====================
//
// base[j] = f[j-1] (self_ref=true, 决策 j 取 1..i, 分区形自己转移, f[0]=0)
//           或 g[j] (self_ref=false, 决策 j 取 0..i, 静态)。
// 新决策 i 一加入就可能成为状态 i 的最优决策(j=i 合法), 所以"先加入后查询"。
// 适用: opt 非增 (对应"贡献二阶导非正取 min / 非负取 max")。
// 复杂度 O(n log n)。
//
//   auto w = [&](int j,int i) -> long long { return cost(j,i); };
//   QuadrangleMonotoneStack<long long, decltype(w)> st(n, w, /*maximize=*/true, /*self_ref=*/true);
//   st.run();   // st.f[1..n]

template <class T, class W>
struct QuadrangleMonotoneStack {
    int n;
    bool maximize, self_ref;
    T INF;
    W w;
    std::vector<T> f, g;
    std::vector<int> opt;
    std::vector<int> st, die;   // die[k]: st[k] 被 st[k-1] 反超的 (最小) 位置; die[0]=n+1

    QuadrangleMonotoneStack(int _n, W _w, bool _maximize = false, bool _self_ref = false,
                            T _INF = std::numeric_limits<T>::max() / 4)
        : n(_n), maximize(_maximize), self_ref(_self_ref), INF(_INF), w(_w) {
        f.assign(n + 1, maximize ? -INF : INF);
        g.assign(n + 1, 0);
        opt.assign(n + 1, 0);
    }

    T base_of(int j) { return self_ref ? f[j - 1] : g[j]; }
    T cand(int j, int x) {
        T base = base_of(j);
        if (base >= INF / 2 || base <= -INF / 2) return maximize ? -INF : INF;
        return base + w(j, x);
    }
    bool atleast(T a, T b) const { return maximize ? a >= b : a <= b; }
    // [lo,hi] 内第一个 a 不劣于 b 的位置; 无则 hi+1
    int first_atleast(int a, int b, int lo, int hi) {
        int pos = hi + 1;
        while (lo <= hi) {
            int m = (lo + hi) >> 1;
            if (atleast(cand(a, m), cand(b, m))) pos = m, hi = m - 1;
            else lo = m + 1;
        }
        return pos;
    }

    void run() {
        if (self_ref) f[0] = 0;
        int start = self_ref ? 1 : 0;
        st.clear(); die.clear();
        st.push_back(start); die.push_back(n + 1);      // 最左决策永远垫底
        for (int i = 1; i <= n; ++i) {
            // 加入决策 i (合法状态 x >= i; self_ref 用 f[i-1], 此时已算出)
            if (i > start) {
                while (true) {
                    int top = st.back();
                    int c = first_atleast(top, i, i, n);  // top 在何处反超 i
                    if (c == i) break;                     // i 一出生就被 top 压制, 丢弃
                    if (st.size() >= 2 && die.back() <= c) { st.pop_back(); die.pop_back(); continue; }
                    st.push_back(i); die.push_back(c);
                    break;
                }
            }
            // 查询状态 i: 弹掉已被下方决策反超的栈顶
            while (st.size() >= 2 && die.back() <= i) { st.pop_back(); die.pop_back(); }
            int j = st.back();
            f[i] = cand(j, i);
            opt[i] = j;
        }
    }
};
