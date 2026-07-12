using i64 = long long;
using i128 = __int128;

constexpr i64 qp(i64 p, i64 q, i64 m) {
    if (q == 0) {
        return 1;
    }
    p %= m;
    if (p == 0) {
        return 0;
    }
    i64 r = 1;
    while (q) {
        if (q & 1) {
            r = r * p % m;
        }
        p = p * p % m;
        q >>= 1;
    }
    return r;
}

i64 exgcd(i64& x, i64& y, i64 a, i64 b) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    i64 res = exgcd(x, y, b, a % b);
    i64 tmp = y;
    y = x - (a / b) * y;
    x = tmp;
    return res;
}

i64 inv(i64 x, i64 m) {
    i64 a, b;
    exgcd(a, b, x, m);
    return (a % m + m) % m;
}

template<typename T>
i64 CRT(int n, T& a, T& b) {
    i64 A = 1;
    for (int i = 0; i < n; i++) {
        A *= a[i];
    }

    i128 ans = 0;
    for (int i = 0; i < n; i++) {
        ans += i128(A / a[i]) * inv(A / a[i], a[i]) % A * b[i] % A;
        ans %= A;
    }

    return i64(ans);
}

struct BinomModPrimePower {
    i64 p, a, pa;
    std::vector<i64> f;

    i64 nu(i64 x) {
        i64 res = 0;
        while (x) {
            x /= p;
            res += x;
        }
        return res;
    }

    BinomModPrimePower(i64 _p, i64 _a, i64 _pa) : p(_p), a(_a), pa(_pa), f(_pa) {
        f[0] = 1;
        for (int i = 1; i < pa; i++) {
            f[i] = (i % p == 0) ? (f[i - 1]) : (f[i - 1] * i % pa);
        }
    }

    i64 fact(i64 x) {
        i64 is_neg = (p != 2 || pa < 8);
        i64 res = 1;
        while (x > 1) {
            if (is_neg & (x / pa)) {
                res = pa - res;
            }
            res = res * f[x % pa] % pa;
            x /= p;
        }
        return res;
    }

    i64 operator() (i64 n, i64 m) {
        i64 c = nu(n) - nu(n - m) - nu(m);
        
        if (c >= a) {
            return 0;
        }

        i64 fn = fact(n);
        i64 fm = fact(m);
        i64 fnm = fact(n - m);

        i64 res = inv(fnm * fm % pa, pa) * fn % pa;

        i64 b = p;
        while (c) {
            if (c & 1) {
                res = res * b % pa;
            }
            b = b * b % pa;
            c >>= 1;
        }

        return res;
    }
};

struct exLucas {
    i64 mod;
    std::vector<BinomModPrimePower> a;
    std::vector<i64> crt_a, crt_b;
    exLucas(i64 _mod) : mod(_mod) {
        i64 cpy = mod;
        for (i64 i = 2; i * i <= mod; i++) {
            if (mod % i == 0) {
                i64 tmp_r = 0;
                crt_a.emplace_back(1);
                while (mod % i == 0) {
                    tmp_r++;
                    crt_a.back() *= i;
                    mod /= i;
                }
                a.emplace_back(i, tmp_r, crt_a.back());
            }
        }
        if (mod > 1) {
            crt_a.emplace_back(mod);
            a.emplace_back(mod, 1, crt_a.back());
        }
        mod = cpy;
        crt_b.resize(crt_a.size());
    }
    i64 operator() (i64 n, i64 m) {
        if (n < m || m < 0) {
            return 0;
        }
        for (int i = 0; i < crt_a.size(); i++) {
            crt_b[i] = a[i](n, m);
        }
        return CRT(crt_a.size(), crt_a, crt_b);
    }
};