std::mt19937_64 rng(1231);

template<typename T>
struct Treap {
    int tot = 0;
    int root = 1;
    struct node {
        int val, sz, tag, hv;
        T data;
        int ls, rs;
        node(int _val, T _data) : val(_val), data(_data) {
            hv = rng();
            tag = 0;
            sz = 1;
            ls = rs = 0;
        }
        node() = default;
    };

    std::vector<node> ds;
    Treap(int _n) : ds(_n), tot(0), root(1) {};

    void push_down(int p) {
        int x = ds[p].tag;
        ds[p].tag = 0;
        if (ds[p].ls) {
            ds[ds[p].ls].tag += x;
            ds[ds[p].ls].val += x;
        }
        if (ds[p].rs) {
            ds[ds[p].rs].tag += x;
            ds[ds[p].rs].val += x;
        }
    }

    void push_up(int p) {
    }

    void add(int p) {
        if (p == 0) {
            return;
        }
        ds[p].val++;
        ds[p].tag++;
    }

    T find(int p, int x) {
        if (p == 0) {
            return T();
        }
        if (ds[p].tag != 0) {
            push_down(p);
        }
        if (ds[p].val == x) {
            return ds[p].data;
        } else if (ds[p].val > x) {
            return find(ds[p].ls, x);
        } else {
            return find(ds[p].rs, x);
        }
    }

    void split_val(int p, int x, int &r1, int &r2) {
        if (p == 0) {
            r1 = r2 = 0;
            return;
        }
        if (ds[p].tag != 0) {
            push_down(p);
        }
        if (ds[p].val == x) {
            r1 = p;
            r2 = ds[p].rs;
            ds[p].rs = 0;
        } else if (ds[p].val < x) {
            split_val(ds[p].rs, x, ds[p].rs, r2);
            r1 = p;
        } else {
            split_val(ds[p].ls, x, r1, ds[p].ls);
            r2 = p;
        }
        push_up(p);
    }

    int merge(int p1, int p2) {
        if (!p1 || !p2) {
            return p1 | p2;
        }
        if (ds[p1].hv < ds[p2].hv) {
            push_down(p1);
            ds[p1].rs = merge(ds[p1].rs, p2);
            push_up(p1);
            return p1;
        } else {
            push_down(p2);
            ds[p2].ls = merge(p1, ds[p2].ls);
            push_up(p2);
            return p2;
        }
    }

    int new_subtree(int _val, T _data) {
        ds[++tot] = node(_val, _data);
        return tot;
    }
};

using pii = std::pair<int, int>;

constexpr int N = 5e5;

void solve() {
    int Q, c;
    std::cin >> Q >> c;
    Treap<pii> row(N + 5), col(N + 5);
    row.new_subtree(1, pii(c, -1));
    col.new_subtree(1, pii(c, -1));
    for (int j = 0; j < Q; j++) {
        int op;
        int x, y;
        std::cin >> op >> x >> y;
        if (op == 1) {
            int r1, r2;
            row.split_val(row.root, x, r1, r2);
            int idx = row.new_subtree(x + 1, pii(y, j));
            row.add(r2);
            int nw = row.merge(r1, idx);
            row.root = row.merge(nw, r2);
        } else if (op == 2) {
            int r1, r2;
            col.split_val(col.root, x, r1, r2);
            int idx = col.new_subtree(x + 1, pii(y, j));
            col.add(r2);
            int nw = col.merge(r1, idx);
            col.root = col.merge(nw, r2);
        } else {
            pii a1 = row.find(row.root, x);
            pii a2 = col.find(col.root, y);
            std::cout << (a1.second < a2.second ? a2.first : a1.first) << '\n';;
        }
    }
}
