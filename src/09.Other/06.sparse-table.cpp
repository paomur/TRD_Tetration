struct SparseTable {
    int n, max_log;
    vvl st;

    // ВАЖНО: Операция должна быть идемпотентной: f(x, x) = x
    // Меняй min на max, std::gcd, &, | в зависимости от задачи
    inline ll merge(ll a, ll b) {
        return min(a, b); 
    }

    // Построение за O(N log N)
    SparseTable(const vl& a) {
        n = sz(a);
        if (n == 0) return;
        
        max_log = std::__lg(n) + 1; // Быстрый логарифм за O(1)
        st.assign(max_log, vl(n));

        for (int i = 0; i < n; ++i) {
            st[0][i] = a[i];
        }

        for (int j = 1; j < max_log; ++j) {
            for (int i = 0; i + (1 << j) <= n; ++i) {
                st[j][i] = merge(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    // Запрос на отрезке [L, R] (включительно, 0-индексация) за O(1)
    ll query(int l, int r) {
        if (l > r) swap(l, r); 
        int j = std::__lg(r - l + 1);
        return merge(st[j][l], st[j][r - (1 << j) + 1]);
    }
};

/*
 * Использование:
 * vl a = {1, 5, 2, -3, 4, 8};
 * SparseTable st(a);
 * cout << st.query(1, 4) << endl; // Выведет -3
 */
