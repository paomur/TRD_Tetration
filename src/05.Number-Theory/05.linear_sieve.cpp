struct LinearSieve {
    int n;
    vector<int> lp; // lp[i] - минимальный простой делитель числа i
    vector<int> pr; // список всех простых чисел до n

    LinearSieve(int _n) : n(_n) {
        lp.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) {
            if (lp[i] == 0) {
                lp[i] = i;
                pr.pb(i);
            }
            // Каждое составное число i * p посещается ровно один раз!
            for (int p : pr) {
                if (p > lp[i] || (ll)i * p > n) break;
                lp[i * p] = p;
            }
        }
    }

    // Проверка на простоту за O(1)
    bool is_prime(int x) {
        if (x < 2) return false;
        return lp[x] == x;
    }

    // Быстрая факторизация числа за O(количество делителей) ~ O(log X)
    vl get_factors(int x) {
        vl factors;
        while (x > 1) {
            factors.pb(lp[x]);
            x /= lp[x];
        }
        return factors;
    }
};

