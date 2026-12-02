constexpr double EPS = 1e-9;

template<typename T>
struct P {
    T x, y;
    P(T _x = 0, T _y = 0) : x(_x), y(_y) {}
    P operator+ (const P& r) const { return {x + r.x, y + r.y}; }
    P operator- (const P& r) const { return {x - r.x, y - r.y}; }
    P operator* (T r) const { return {x * r, y * r}; }
    
    template<typename U> operator P<U>() const { return P<U>(x, y); }
};

template<typename T> T Dot(const P<T>& a, const P<T>& b) { return a.x * b.x + a.y * b.y; }
template<typename T> T Cross(const P<T>& a, const P<T>& b) { return a.x * b.y - a.y * b.x; }

template<typename T>
struct Line {
    P<T> a, b;
    Line() = default;
    Line(P<T> _a, P<T> _b) : a(_a), b(_b) {}
};

template<typename T>
P<double> GetIP(const Line<T>& a, const Line<T>& b) {
    P<T> va = a.b - a.a, vb = b.b - b.a;
    double t = (double)Cross(vb, a.a - b.a) / Cross(va, vb);
    return P<double>(a.a) + P<double>(va) * t;
}

template<typename T>
std::vector<P<double>> HPI(const std::vector<Line<T>>& L) {
    auto on_right = [](const Line<T>& l, const Line<T>& a, const Line<T>& b) {
        P<double> vl = P<double>(l.b - l.a);
        return Cross(vl, GetIP(a, b) - P<double>(l.a)) < -EPS;
    };

    int n = L.size();
    std::vector<std::pair<int, double>> p(n);
    for (int i = 0; i < n; ++i) {
        P<T> v = L[i].b - L[i].a;
        p[i] = {i, std::atan2((double)v.y, (double)v.x)};
    }

    std::sort(p.begin(), p.end(), [&](const std::pair<int, double>& A, const std::pair<int, double>& B) {
        if (std::abs(A.second - B.second) > EPS) return A.second < B.second;
        return Cross(L[A.first].b - L[A.first].a, L[B.first].a - L[A.first].a) < 0;
    });

    std::vector<Line<T>> opt;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || std::abs(p[i].second - p[i - 1].second) > EPS) {
            opt.push_back(L[p[i].first]);
        }
    }

    n = opt.size();
    int head = 0, tail = 0;
    std::vector<int> q(n + 1);

    for (int i = 0; i < n; ++i) {
        while (tail - head > 1 && on_right(opt[i], opt[q[tail - 1]], opt[q[tail - 2]])) tail--;
        while (tail - head > 1 && on_right(opt[i], opt[q[head]], opt[q[head + 1]])) head++;
        q[tail++] = i;
    }
    
    while (tail - head > 1 && on_right(opt[q[head]], opt[q[tail - 1]], opt[q[tail - 2]])) tail--;
    while (tail - head > 1 && on_right(opt[q[tail - 1]], opt[q[head]], opt[q[head + 1]])) head++;

    if (tail - head < 3) return {};

    std::vector<P<double>> res;
    for (int i = head; i < tail - 1; ++i) res.push_back(GetIP(opt[q[i]], opt[q[i + 1]]));
    res.push_back(GetIP(opt[q[tail - 1]], opt[q[head]]));

    // a convex CCW polygon with positive area is required; otherwise empty
    int k = res.size();
    double area2 = 0, scale = 0;
    for (int i = 0; i < k; ++i) {
        area2 += Cross(res[i], res[(i + 1) % k]);
        scale = std::max(scale, std::max(std::abs(res[i].x), std::abs(res[i].y)));
    }
    if (std::abs(area2) < EPS * (scale * scale + 1)) return {};   // degenerate (point/segment)
    if (area2 < 0) return {};
    for (int i = 0; i < k; ++i) {
        P<double> u = res[(i + 1) % k] - res[i], v = res[(i + 2) % k] - res[(i + 1) % k];
        if (Cross(u, v) < -EPS * (std::sqrt(Dot(u, u) * Dot(v, v)) + 1)) return {};
    }
    return res;

    // O(m^2) alternative, kept for reference: a vertex violating any half-plane
    // implies the intersection is empty.
    // for (const P<double>& p : res) {
    //     for (const Line<T>& l : opt) {
    //         P<double> vl = P<double>(l.b - l.a);
    //         P<double> w = p - P<double>(l.a);
    //         if (Cross(vl, w) < -EPS * (std::abs(vl.x * w.y) + std::abs(vl.y * w.x) + 1)) return {};
    //     }
    // }
    // return res;
}
