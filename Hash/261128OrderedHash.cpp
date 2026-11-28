// 有序数组哈希（多项式哈希）
// 底数随机、模数取素数 2^61-1，随机底数在运行时确定，抗卡。
// 用法：hash_ordered(a);  a 可以是 std::string / std::vector<int> / int[] 等
using u64 = unsigned long long;
using u128 = __uint128_t;
const u64 HMOD = (1ull << 61) - 1;

static u64 hmul(u64 a, u64 b) {
    u128 c = (u128)a * b;
    u64 r = (u64)(c >> 61) + (u64)(c & HMOD);
    return r >= HMOD ? r - HMOD : r;
}
static u64 hadd(u64 a, u64 b) {
    a += b;
    return a >= HMOD ? a - HMOD : a;
}
static u64 hbase() {
    static u64 b = [] {
        std::mt19937_64 e((u64)std::chrono::steady_clock::now().time_since_epoch().count());
        u64 x;
        do {
            x = e() % HMOD;
        } while (x < 2);
        return x;
    }();
    return b;
}
template<typename T>
u64 hash_ordered(const T& a) {
    u64 h = 0, b = hbase();
    for (auto x : a) {
        h = hadd(hmul(h, b), ((u64)(long long)x + 1) % HMOD);
    }
    return h;
}
