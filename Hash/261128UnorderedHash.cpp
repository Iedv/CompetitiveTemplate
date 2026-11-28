// 无序数组（多重集）哈希：只与每个值出现的次数有关，与顺序无关
// 做法：把每个元素用带随机种子的 splitmix64 映射后求和。
// 随机种子运行时确定，抗卡；相同元素出现多次会被计入多次。
// 用法：hash_unordered(a);  a 是 std::vector<int> / std::vector<long long> 等
using u64 = unsigned long long;

static u64 hsplitmix(u64 x) {
    x += 0x9e3779b97f4a7c15ull;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
    return x ^ (x >> 31);
}
static u64 hseed() {
    static u64 s = [] {
        std::mt19937_64 e((u64)std::chrono::steady_clock::now().time_since_epoch().count());
        u64 v = e();
        return v ? v : 0x9e3779b97f4a7c15ull;
    }();
    return s;
}
template<typename T>
u64 hash_unordered(const std::vector<T>& a) {
    static u64 seed = hseed();
    u64 h = 0;
    for (auto x : a) {
        h += hsplitmix(((u64)(long long)x) + seed);
    }
    return h;
}
