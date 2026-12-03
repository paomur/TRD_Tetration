struct Fenwick {
    vl tree;
    int n;

    Fenwick(int n) : n(n), tree(n + 1, 0) {}

    // Добавить val к элементу с индексом i (1-indexed)
    void update(int i, ll val) {
        for (; i <= n; i += i & (-i))
            tree[i] += val;
    }

    // Сумма [1, i]
    ll query(int i) {
        ll res = 0;
        for (; i > 0; i -= i & (-i))
            res += tree[i];
        return res;
    }

    // Сумма [l, r], 1-indexed
    ll query(int l, int r) {
        return query(r) - query(l - 1);
    }
};
