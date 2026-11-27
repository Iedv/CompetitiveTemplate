// Handwritten bitset (little-endian bit order).
//
// A bit x is stored at  (ds[x >> 6] >> (x & 63)) & 1.
// Every operation is clipped to the valid range [0, size); bits at positions
// >= size are always kept 0.
//
// For the "binary counter" usage of the J. String problem (see
// ../../bitset.cpp), where a 64-bit window may legitimately spill into the
// padding of the last block, construct the bitset with size = blocks * 64 and
// only read the meaningful prefix afterwards.
//
// Example:
//   Bitset bs(n);
//   bs.set(i);                     // set bit i
//   bs.flip(l, r);                 // flip inclusive range [l, r]
//   bs[i] = true;                  // proxy, also supports bs[i].flip()
//   int p = bs.find_next(x, 1);    // first >= x with bit == 1, size if none
//   int q = bs.find_prev(x, 0);    // last  <= x with bit == 0, -1  if none
//   u64 w = bs.get_next(x);        // w's bit i = bit (x + i), 0 <= i < 64
//   bs.set_next(x, w);             // write 64-bit window starting at x
//
struct Bitset {
    using u64 = unsigned long long;

    int size = 0;      // number of valid bits
    int blocks = 0;    // number of 64-bit blocks = (size + 63) / 64
    std::vector<u64> ds;

    Bitset() = default;
    Bitset(int _size) { resize(_size); }
    Bitset(const std::string &s) { set_string(s); }
    ~Bitset() { std::vector<u64>().swap(ds); }

    void resize(int _size) {
        size = _size;
        blocks = (size + 63) >> 6;
        ds.assign(blocks, 0);
    }
    void reset() { std::fill(ds.begin(), ds.end(), 0); }
    void clear() { reset(); }

    static u64 low_mask(int k) { return k >= 64 ? ~0ull : ((1ull << k) - 1); }
    static u64 range_mask(int l, int r) { return low_mask(r + 1) & ~low_mask(l); }

    // ---- single bit ----
    bool get(int x) const { return (ds[x >> 6] >> (x & 63)) & 1; }
    void set(int x, bool v = true) {
        if (v) ds[x >> 6] |= 1ull << (x & 63);
        else   ds[x >> 6] &= ~(1ull << (x & 63));
    }
    void reset(int x) { set(x, false); }
    void flip(int x) { ds[x >> 6] ^= 1ull << (x & 63); }

    // ---- 64-bit window ----
    // get_next(x): bit i of the result = bit (x + i),  0 <= i < 64
    u64 get_next(int x) const {
        if (x < 0 || x >= size) return 0;
        int b = x >> 6, off = x & 63;
        u64 res = ds[b] >> off;
        if (off != 0 && b + 1 < blocks) res |= ds[b + 1] << (64 - off);
        int rem = size - x;
        return rem < 64 ? (res & low_mask(rem)) : res;
    }
    // get_prev(x): bit i of the result = bit (x - i),  0 <= i < 64
    u64 get_prev(int x) const {
        if (size == 0 || x < 0) return 0;
        if (x >= size) x = size - 1;
        return x < 63 ? rev_low(get_next(0), x + 1) : rev_low(get_next(x - 63), 64);
    }
    void set_next(int x, u64 v) {
        if (x < 0 || x >= size) return;
        write_bits(x, v, std::min(64, size - x));
    }
    void set_prev(int x, u64 v) {
        if (x < 0 || x >= size) return;
        int k = std::min(64, x + 1);
        write_bits(x - k + 1, rev_low(v, k), k);
    }

    // ---- nearest bit equal to v (v in {0, 1}) ----
    int find_next(int x, int v) const {
        if (x < 0) x = 0;
        if (x >= size) return size;
        int b = x >> 6;
        u64 w = block_bits(b, v) & ~low_mask(x & 63);
        if (w) return (b << 6) + ctz(w);
        for (int i = b + 1; i < blocks; i++) {
            u64 t = block_bits(i, v);
            if (t) return (i << 6) + ctz(t);
        }
        return size;
    }
    int find_prev(int x, int v) const {
        if (x >= size) x = size - 1;
        if (x < 0) return -1;
        int b = x >> 6;
        u64 w = block_bits(b, v) & low_mask((x & 63) + 1);
        if (w) return (b << 6) + 63 - clz(w);
        for (int i = b - 1; i >= 0; i--) {
            u64 t = block_bits(i, v);
            if (t) return (i << 6) + 63 - clz(t);
        }
        return -1;
    }
    int find_first(int v = 1) const { return find_next(0, v); }
    int find_last(int v = 1) const { return find_prev(size - 1, v); }

    // ---- range [l, r] (inclusive) ----
    void flip(int l, int r) {
        l = std::max(l, 0); r = std::min(r, size - 1);
        if (l > r) return;
        int bl = l >> 6, br = r >> 6;
        if (bl == br) { ds[bl] ^= range_mask(l & 63, r & 63); return; }
        ds[bl] ^= ~low_mask(l & 63);
        ds[br] ^= low_mask((r & 63) + 1);
        for (int i = bl + 1; i < br; i++) ds[i] = ~ds[i];
    }
    void set(int l, int r, bool v) {
        l = std::max(l, 0); r = std::min(r, size - 1);
        if (l > r) return;
        int bl = l >> 6, br = r >> 6;
        if (bl == br) {
            u64 m = range_mask(l & 63, r & 63);
            if (v) ds[bl] |= m; else ds[bl] &= ~m;
            return;
        }
        if (v) {
            ds[bl] |= ~low_mask(l & 63);
            ds[br] |= low_mask((r & 63) + 1);
            for (int i = bl + 1; i < br; i++) ds[i] = ~0ull;
        } else {
            ds[bl] &= low_mask(l & 63);
            ds[br] &= ~low_mask((r & 63) + 1);
            for (int i = bl + 1; i < br; i++) ds[i] = 0;
        }
    }

    // ---- popcount ----
    int count() const {
        int res = 0;
        for (int i = 0; i < blocks; i++) res += popcnt(ds[i]);
        return res;
    }
    int count(int l, int r) const {
        l = std::max(l, 0); r = std::min(r, size - 1);
        if (l > r) return 0;
        int bl = l >> 6, br = r >> 6;
        if (bl == br) return popcnt(ds[bl] & range_mask(l & 63, r & 63));
        int res = popcnt(ds[bl] & ~low_mask(l & 63));
        res += popcnt(ds[br] & low_mask((r & 63) + 1));
        for (int i = bl + 1; i < br; i++) res += popcnt(ds[i]);
        return res;
    }
    bool any() const {
        for (int i = 0; i < blocks; i++) if (ds[i]) return true;
        return false;
    }
    bool none() const { return !any(); }
    bool all() const { return count() == size; }

    // ---- bitwise operators (operands must share the same size) ----
    Bitset& operator&=(const Bitset &o) { for (int i = 0; i < blocks; i++) ds[i] &= o.ds[i]; return *this; }
    Bitset& operator|=(const Bitset &o) { for (int i = 0; i < blocks; i++) ds[i] |= o.ds[i]; return *this; }
    Bitset& operator^=(const Bitset &o) { for (int i = 0; i < blocks; i++) ds[i] ^= o.ds[i]; return *this; }
    friend Bitset operator&(Bitset a, const Bitset &b) { return a &= b; }
    friend Bitset operator|(Bitset a, const Bitset &b) { return a |= b; }
    friend Bitset operator^(Bitset a, const Bitset &b) { return a ^= b; }
    Bitset operator~() const {
        Bitset res(*this);
        for (int i = 0; i < blocks; i++) res.ds[i] = ~res.ds[i];
        res.trim();
        return res;
    }
    Bitset operator<<(int k) const {
        Bitset res(size);
        if (k >= size) return res;
        int bk = k >> 6, off = k & 63;
        for (int i = bk; i < blocks; i++) {
            u64 v = ds[i - bk] << off;
            if (off != 0 && i - bk - 1 >= 0) v |= ds[i - bk - 1] >> (64 - off);
            res.ds[i] = v;
        }
        res.trim();
        return res;
    }
    Bitset operator>>(int k) const {
        Bitset res(size);
        if (k >= size) return res;
        int bk = k >> 6, off = k & 63;
        for (int i = 0; i + bk < blocks; i++) {
            u64 v = ds[i + bk] >> off;
            if (off != 0 && i + bk + 1 < blocks) v |= ds[i + bk + 1] << (64 - off);
            res.ds[i] = v;
        }
        res.trim();
        return res;
    }
    bool operator==(const Bitset &o) const {
        if (size != o.size) return false;
        for (int i = 0; i < blocks; i++) if (ds[i] != o.ds[i]) return false;
        return true;
    }
    bool operator!=(const Bitset &o) const { return !(*this == o); }

    // ---- QOL ----
    std::string to_string() const {
        std::string s(size, '0');
        for (int i = 0; i < size; i++) if (get(i)) s[i] = '1';
        return s;
    }
    void set_string(const std::string &s) {
        resize((int)s.size());
        for (int i = 0; i < (int)s.size(); i++) if (s[i] == '1') set(i, true);
    }
    void print() const { std::cout << to_string() << '\n'; }

    // proxy: bs[i] = v; bs[i].flip(); if (bs[i]) ...
    struct Ref {
        Bitset *b; int x;
        Ref(Bitset *b_, int x_) : b(b_), x(x_) {}
        operator bool() const { return b->get(x); }
        Ref& operator=(bool v) { b->set(x, v); return *this; }
        Ref& operator=(const Ref &o) { b->set(x, (bool)o); return *this; }
        Ref& flip() { b->flip(x); return *this; }
        bool operator~() const { return !b->get(x); }
    };
    Ref operator[](int x) { return Ref(this, x); }
    bool operator[](int x) const { return get(x); }

private:
    static u64 rev64(u64 x) {
        x = (x >> 32) | (x << 32);
        x = ((x & 0xffff0000ffff0000ull) >> 16) | ((x & 0x0000ffff0000ffffull) << 16);
        x = ((x & 0xff00ff00ff00ff00ull) >> 8) | ((x & 0x00ff00ff00ff00ffull) << 8);
        x = ((x & 0xf0f0f0f0f0f0f0f0ull) >> 4) | ((x & 0x0f0f0f0f0f0f0f0full) << 4);
        x = ((x & 0xccccccccccccccccull) >> 2) | ((x & 0x3333333333333333ull) << 2);
        x = ((x & 0xaaaaaaaaaaaaaaaaull) >> 1) | ((x & 0x5555555555555555ull) << 1);
        return x;
    }
    static u64 rev_low(u64 x, int k) { return rev64(x) >> (64 - k); }
    static int popcnt(u64 x) { return __builtin_popcountll(x); }
    static int ctz(u64 x) { return __builtin_ctzll(x); }
    static int clz(u64 x) { return __builtin_clzll(x); }

    // bits of block i, complemented when v == 0, with padding removed
    u64 block_bits(int i, int v) const {
        u64 w = ds[i];
        if (v == 0) w = ~w;
        if (i == blocks - 1) w &= low_mask(size - ((blocks - 1) << 6));
        return w;
    }
    // write the low k bits of v at positions [pos, pos + k)
    void write_bits(int pos, u64 v, int k) {
        if (k <= 0) return;
        int b = pos >> 6, off = pos & 63;
        int fit = std::min(k, 64 - off);
        u64 m = low_mask(off + fit) & ~low_mask(off);
        ds[b] = (ds[b] & ~m) | ((v & low_mask(fit)) << off);
        if (k > fit) {
            u64 m2 = low_mask(k - fit);
            ds[b + 1] = (ds[b + 1] & ~m2) | ((v >> fit) & m2);
        }
    }
    void trim() {
        if (blocks && (size & 63)) ds[blocks - 1] &= low_mask(size & 63);
    }
};
