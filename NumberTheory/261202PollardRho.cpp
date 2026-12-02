i64 modmul(i64 x, i64 y, i64 m) {
    u64 q = (u64)((long double)x * y / m);
    i64 r = (i64)((u64)x * (u64)y - q * (u64)m);
    if (r < 0) r += m;
    else if (r >= m) r -= m;
    return r;
}

i64 qp(i64 p, i64 q, i64 m) {
    if (q == 0) {
        return 1;
    }
    i64 r = 1;
    while (q) {
        if (q & 1) {
            r = modmul(r, p, m);
        }
        p = modmul(p, p, m);
        q >>= 1;
    }
    return r;
}

constexpr i64 MR_TEST[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

bool mr(i64 x) {
    if (x <= 3) {
        return x >= 2;
    }
    if (~x & 1) {
        return false;
    }
    i64 s = x - 1, c = 0;
    while (s % 2 == 0) {
        s >>= 1;
        c++;
    }

    for (i64 p : MR_TEST) {
        if (p >= x) break;
        i64 v = qp(p, s, x);

        if (v == 1) {
            continue;
        }
        for (int j = 0; j < c; j++) {
            if (v == x - 1) {
                break;
            }
            v = modmul(v, v, x);
        }

        if (v != x - 1) {
            return false;
        }
    }
    return true;
}

std::mt19937_64 rng(time(0));

i64 get_factor(i64 a, i64 seed) {
    auto f = [&](i64 v) {
        i64 r = modmul(v, v, a), c = a - seed;
        return r >= c ? r - c : r + seed;
    };
    i64 x = rng() % (a - 1) + 1, y = x, q = 1, g = 1, xs = x;
    for (int r = 1; ; r <<= 1) {
        y = x;
        for (int k = 0; k < r; k += 128) {
            xs = x;
            int lim = std::min(128, r - k);
            for (int i = 0; i < lim; i++) {
                x = f(x);
                q = modmul(q, x > y ? x - y : y - x, a);
            }
            g = std::gcd(q, a);
            if (g != 1) break;
        }
        if (g == 1) continue;
        if (g == a) {
            x = xs;
            do {
                x = f(x);
                g = std::gcd(x > y ? x - y : y - x, a);
            } while (g == 1);
        }
        return g;
    }
}

void factor (i64 a, std::vector<i64>& d) {
    if (a <= 1) {
        return;
    }
    if (mr(a)) {
        d.emplace_back(a);
    } else {
        i64 f = a;
        for (; f >= a; f = get_factor(a, rng() % (a - 1) + 1));
        factor(a / f, d);
        factor(f, d);
    }
}
