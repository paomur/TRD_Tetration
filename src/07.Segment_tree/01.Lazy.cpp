struct lazy_segment_tree {
    int n;
    vl tree;
    vl lazy;
    
    ll neutral_element = 0; // Для суммы: 0, для min: 1e18, для max: -1e18
    ll lazy_neutral = 0;    // Значение "нет отложенной операции" (0 для прибавления)

    // 1. Как объединять ответы детей?
    ll combine(ll a, ll b) {
        return a + b; 
    }

    // 2. Как применить отложенную операцию к узлу?
    // (Для суммы: прибавление val увеличит сумму на val * длина_отрезка)
    // (Если бы искали минимум, то было бы просто tree[v] += val)
    void apply(int v, int tl, int tr, ll val) {
        tree[v] += val * (tr - tl + 1); 
        lazy[v] += val;
    }

    // 3. Проталкивание (push) отложенной операции в детей
    void push(int v, int tl, int tr) {
        if (lazy[v] != lazy_neutral) {
            int tm = (tl + tr) / 2;
            apply(v * 2, tl, tm, lazy[v]);
            apply(v * 2 + 1, tm + 1, tr, lazy[v]);
            lazy[v] = lazy_neutral; // очищаем обещание
        }
    }

    void build(const vl& a, int v, int tl, int tr) {
        if (tl == tr) {
            tree[v] = a[tl];
        } else {
            int tm = (tl + tr) / 2;
            build(a, v * 2, tl, tm);
            build(a, v * 2 + 1, tm + 1, tr);
            tree[v] = combine(tree[v * 2], tree[v * 2 + 1]);
        }
    }

    void update_range(int v, int tl, int tr, int l, int r, ll val) {
        if (l > r) {
            return;
        }
        if (l == tl && r == tr) {
            apply(v, tl, tr, val);
        } else {
            push(v, tl, tr); // обязательно проталкиваем перед спуском
            int tm = (tl + tr) / 2;
            update_range(v * 2, tl, tm, l, min(r, tm), val);
            update_range(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r, val);
            tree[v] = combine(tree[v * 2], tree[v * 2 + 1]);
        }
    }

    ll query_range(int v, int tl, int tr, int l, int r) {
        if (l > r) {
            return neutral_element;
        }
        if (l == tl && r == tr) {
            return tree[v];
        }
        push(v, tl, tr); // обязательно проталкиваем перед спуском
        int tm = (tl + tr) / 2;
        return combine(
            query_range(v * 2, tl, tm, l, min(r, tm)),
            query_range(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r)
        );
    }

    // --- ПУБЛИЧНЫЕ МЕТОДЫ (ОБЕРТКИ) ---
    
    lazy_segment_tree(const vl& a) {
        n = sz(a);
        tree.assign(4 * n, neutral_element);
        lazy.assign(4 * n, lazy_neutral);
        if (n > 0) {
            build(a, 1, 0, n - 1);
        }
    }

    // Прибавить val на отрезке [l, r] (границы включительно!)
    void update(int l, int r, ll val) {
        update_range(1, 0, n - 1, l, r, val);
    }

    // Узнать сумму на отрезке [l, r] (границы включительно!)
    ll query(int l, int r) {
        return query_range(1, 0, n - 1, l, r);
    }
};