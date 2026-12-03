struct segment_tree {
    int n;
    vl tree;
    ll neutral_element = 0; // Для суммы: 0. Для минимума: 1e18. Для максимума: -1e18.

    // Функция комбинирования (легко поменять сумму на min / max)
    ll combine(ll a, ll b) {
        return a + b; 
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

    void update_node(int v, int tl, int tr, int pos, ll val) {
        if (tl == tr) {
            tree[v] = val; // Если нужно прибавление, то tree[v] += val;
        } else {
            int tm = (tl + tr) / 2;
            if (pos <= tm) {
                update_node(v * 2, tl, tm, pos, val);
            } else {
                update_node(v * 2 + 1, tm + 1, tr, pos, val);
            }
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
        int tm = (tl + tr) / 2;
        return combine(
            query_range(v * 2, tl, tm, l, min(r, tm)),
            query_range(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r)
        );
    }

    // --- ПУБЛИЧНЫЕ МЕТОДЫ (ОБЕРТКИ) ---
    
    // Конструктор: строим дерево сразу из вектора
    segment_tree(const vl& a) {
        n = sz(a);
        tree.assign(4 * n, neutral_element);
        if (n > 0) {
            build(a, 1, 0, n - 1);
        }
    }

    // Запрос на отрезке [l, r] (границы включительно!)
    ll query(int l, int r) {
        return query_range(1, 0, n - 1, l, r);
    }

    // Обновление элемента в позиции pos
    void update(int pos, ll val) {
        update_node(1, 0, n - 1, pos, val);
    }
};