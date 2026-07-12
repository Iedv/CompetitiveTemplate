#include <bits/stdc++.h>

class AC {

private:
    int tot;
    std::vector<std::array<int, 26>> trie;
    std::vector<int> fail, is_end;

public:
    AC(int _n) : trie(_n), fail(_n), is_end(_n), tot(0) {}; 
    void insert(const std::string& s) {
        if (trie.empty()) {
            trie.resize(s.size() * 2 + 2);
            tot = 0;
        }
        int now = 0;
        for (int i = 0; i < s.size(); i++) {
            if (trie[now][s[i] - 'a']) {
                now = trie[now][s[i] - 'a'];
            } else {
                trie[now][s[i] - 'a'] = ++tot;
                now = tot;
            }
        }
        is_end[now]++;
    }
    void build() {
        std::queue<int> q;
        for (int ch = 0; ch < 26; ch++) {
            if (trie[0][ch]) {
                q.push(trie[0][ch]);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int ch = 0; ch < 26; ch++) {
                if (!trie[u][ch]) {
                    trie[u][ch] = trie[fail[u]][ch];
                } else {
                    fail[trie[u][ch]] = trie[fail[u]][ch];
                    q.push(trie[u][ch]);
                }
            }
        }
    }
    int work(const std::string& s) {
        int res = 0;
        int now = 0;
        for (int i = 0; i < s.size(); i++) {
            now = trie[now][s[i] - 'a'];
            for (int j = now; j != 0; j = fail[j]) {
                if (is_end[j] == -1) {
                    break;
                }
                res += is_end[j];
                is_end[j] = -1;
            }
        }
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    int n;
    std::cin >> n;
    AC ac(1000001);
    for (int i = 0; i < n; i++) {
        std::string s;
        std::cin >> s;
        ac.insert(s);
    }
    ac.build();
    std::string t;
    std::cin >> t;
    std::cout << ac.work(t) << '\n';
}