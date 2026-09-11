/**
 * S 是字符集大小（不包括隐式结尾字符）
 * ch[u][c] 中 c 可以是正式字符（0~S-1），也可以是结尾（S）
 * 所有 ch, st, len, link, s 都是 1-index
 * len[u] 表示 u 节点压缩的字符片段的长度
 * t[u] 表示 u 的入边对应子串在 s 中的起始位置
 * tot 是节点总数，n 是字符串长度，需要手动添加隐式结尾字符
 */
template<int S, int INF = 0x3f3f3f3f>
struct SuffixTree {
    std::vector<std::array<int, S + 1>> ch;
    std::vector<int> st, len, link, s;
    int now = 1, rem = 0, n = 0, tot = 1;

    SuffixTree() {
        s.resize(1);
        st.resize(2);
        len.resize(2);
        len[0] = INF;
        ch.resize(2);
        link.resize(2);
    }

    int new_node(int s, int le) {
        ++tot;
        st.emplace_back(s);
        len.emplace_back(le);
        ch.emplace_back();
        link.emplace_back(0);
        return tot;
    }

    void extend(int x) {
        s.emplace_back(x);
        ++n;
        ++rem;
        for (int lst = 1; rem; ) {
            while (rem > len[ch[now][s[n - rem + 1]]]) {
                rem -= len[now = ch[now][s[n - rem + 1]]];
            }
            int v = ch[now][s[n - rem + 1]], c = s[st[v] + rem - 1];
            if (!v || x == c) {
                lst = link[lst] = now;
                if (!v) {
                    ch[now][s[n - rem + 1]] = new_node(n, INF);
                } else {
                    break;
                }
            } else {
                int u = new_node(st[v], rem - 1);
                ch[u][c] = v;
                ch[u][x] = new_node(n, INF);
                st[v] += rem - 1;
                len[v] -= rem - 1;
                lst = link[lst] = u;
                ch[now][s[n - rem + 1]] = u;
            }
            if (now == 1) {
                --rem;
            } else {
                now = link[now];
            }
        }
    }
};