// 高斯消元（浮点，默认 double，列主元）
// a 是 n×m 矩阵，原地化为最简行阶梯（对角形）：
//   n < m 时左上 n×n 尽量化为对角；n > m 时底部若干行化为 0。
// 返回秩。
template <typename T = double>
int gauss(std::vector<std::vector<T>>& a) {
    const T eps = 1e-9;
    int n = a.size(), m = a[0].size(), r = 0;
    std::vector<int> p;                        // 每行主元所在列
    for (int c = 0; c < m && r < n; c++) {     // 第一步：列主元，消成上三角
        int mx = r;
        for (int i = r + 1; i < n; i++) {
            if (std::abs(a[i][c]) > std::abs(a[mx][c])) {
                mx = i;
            }
        }
        if (std::abs(a[mx][c]) < eps) {        // 该列无主元
            continue;
        }
        std::swap(a[r], a[mx]);
        for (int i = r + 1; i < n; i++) {
            T f = a[i][c] / a[r][c];
            for (int j = c; j < m; j++) {
                a[i][j] -= f * a[r][j];
            }
        }
        p.push_back(c);
        r++;
    }
    for (int i = r - 1; i >= 0; i--) {         // 第二步：上三角，消成对角
        int c = p[i];
        T inv = 1 / a[i][c];
        for (int j = c; j < m; j++) {
            a[i][j] *= inv;
        }
        for (int k = 0; k < i; k++) {
            T f = a[k][c];
            for (int j = c; j < m; j++) {
                a[k][j] -= f * a[i][j];
            }
        }
    }
    return r;
}
