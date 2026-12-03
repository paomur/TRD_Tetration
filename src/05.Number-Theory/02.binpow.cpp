ll binpow(ll a, ll b, ll m) {
    a %= m;         // Оптимизация: если база изначально больше модуля
    ll res = 1 % m; // Защита от хитрого краевого случая m = 1
    
    while (b > 0) {
        if (b & 1) { // Если нулевой бит единичный (b - нечетное)
            res = res * a % m;
        }
        a = a * a % m; // Возводим базу в квадрат
        b >>= 1;       // Сдвигаем биты вправо (делим b на 2)
    }
    return res;
}
ll mul(ll a, ll b, ll m) {
    return (ll)((__int128_t)a * b % m); 
}
ll binmul(ll a, ll b, ll m) { // mvsc
    a %= m; b %= m;
    ll res = 0;
    
    while (b > 0) {
        if (b & 1) {
            res += a;
            if (res >= m) res -= m; // Быстрее, чем res = (res + a) % m
        }
        a += a;
        if (a >= m) a -= m; // Быстрее, чем a = (a + a) % m
        b >>= 1;
    }
    return res;
}
