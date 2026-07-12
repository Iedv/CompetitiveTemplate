auto Binom = [](i64 n, i64 m, i64 mod) -> i64 {
    if (n < m) {
        return 0;
    }
    return frac[n] * ifrac[n - m] % mod * ifrac[m] % mod;
};

auto Lucas = [Binom](auto&& self, i64 n, i64 m, i64 mod) -> i64 {
    if (m == 0) {
        return 1;
    }
    return self(self, n / mod, m / mod, mod) * Binom(n % mod, m % mod, mod) % mod;
};