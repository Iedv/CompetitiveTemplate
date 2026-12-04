// Hierholzer：欧拉路径 / 回路（模版默认无向图；连通图；保证欧拉路径或回路存在）。
// 用法：Euler e(n); e.add(u, v); e.solve(s) 返回经过每条边恰一次的点序列。
//   求回路：s 取任意有边的点，结果首尾相同。
//   求路径：无向取一个奇度点；有向取出度比入度大 1 的点。
// 改有向图：删掉 add() 里的第二句 adj[v].push_back(...)，其余不变。

struct Euler {
    int n, m = 0;
    std::vector<std::vector<std::pair<int, int> > > adj; // (to, edge_id)
    std::vector<int> used;
    Euler(int _n) : n(_n), adj(_n + 1) {}
    void add(int u, int v) {
        adj[u].push_back({v, m});
        adj[v].push_back({u, m}); // 有向图删掉此行
        ++m;
    }
    std::vector<int> solve(int s) {
        used.assign(m, 0);
        std::vector<int> stk(1, s), path;
        while (!stk.empty()) {
            int u = stk.back();
            while (!adj[u].empty() && used[adj[u].back().second]) adj[u].pop_back();
            if (adj[u].empty()) {
                path.push_back(u);
                stk.pop_back();
            } else {
                int v = adj[u].back().first;
                used[adj[u].back().second] = 1;
                adj[u].pop_back();
                stk.push_back(v);
            }
        }
        std::reverse(path.begin(), path.end());
        return path;
    }
};
