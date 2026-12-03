ull mul_mod(ull a, ull b, ull m) {
    return (__uint128_t)a * b % m;
}

ull pow_mod(ull a, ull e, ull m) {
    ull res = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) res = mul_mod(res, a, m);
        a = mul_mod(a, a, m);
        e >>= 1;
    }
    return res;
}


bool miller_rabin(ull n) {
    if (n < 2) return false;

    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;

    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }

    static const std::vector<ull> bases = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    for (ull a : bases) {
        if (a >= n) continue;

        ull x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1)
            continue;

        bool probably_composite = true;
        for (int r = 0; r < s - 1; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                probably_composite = false;
                break;
            }
        }

        if (probably_composite)
            return false;   
    }

    return true;            
}

ull pollard_rho(ull n) {
    if (n % 2 == 0) return 2;

    // f(x) = x^2 + c (mod n), c выбираем случайно, c=0 и c=-2 — запрещённые точки
    auto f = [&](ull x, ull c) { return (mul_mod(x, x, n) + c) % n; };

    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

    while (true) {
        ull c = rng() % n;
        if (c == 0 || c == n - 2) continue;

        ull x = rng() % n, y = x, prod = 1, g = 1, xs = x, ys = y;
        // t — счётчик шагов, step — размер "пачки" перед вычислением gcd
        const int step = 128;
        int cnt = 0;

        do {
            xs = x;
            ys = y;
            for (int i = 0; i < step && g == 1; ++i) {
                x = f(x, c);
                y = f(f(y, c), c);
                ull diff = x > y ? x - y : y - x;
                if (diff == 0) { g = n; break; } // цикл найден без факторизации
                ull q = mul_mod(prod, diff, n);
                if (q == 0) { g = __gcd(prod, n); break; }
                prod = q;
            }
            if (g == 1) g = __gcd(prod, n);
            ++cnt;
        } while (g == 1 && cnt < 1000000); // защитный лимит

        if (g != 1 && g != n) return g;

        if (g == n) {
            // батч "проскочил" делитель — ищем его медленно, по одному шагу
            ull xx = xs, yy = ys, d = 1;
            while (d == 1) {
                xx = f(xx, c);
                yy = f(f(yy, c), c);
                ull diff = xx > yy ? xx - yy : yy - xx;
                if (diff == 0) break;
                d = __gcd(diff, n);
            }
            if (d != 1 && d != n) return d;
        }
        // иначе пробуем заново с другим c
    }
}
void factorize(ull n, vector<ull>& factors) {
    if (n == 1) return;
    if (miller_rabin(n)) {
        factors.push_back(n);
        return;
    }
    ull d = pollard_rho(n);
    factorize(d, factors);
    factorize(n / d, factors);
}

vector<ull> factorize(ull n) {
    vector<ull> res;
    factorize(n, res);
    sort(res.begin(), res.end());
    return res;
}
