// Безопасное взятие по модулю (работает с отрицательными)
inline ll safe_mod(ll x, ll m) {
    x %= m;
    if (x < 0) x += m;
    return x;
}

// Обобщенная КТО (General CRT)
// Принимает векторы остатков a_i и модулей m_i.
// Возвращает пару {X, LCM}, где X - ответ, LCM - НОК всех модулей (новый модуль).
// Если система несовместна (нет решений), возвращает {-1, -1}.
pair<ll, ll> crt(const vector<ll>& a, const vector<ll>& m) {
    if (a.empty()) return {0, 1};
    
    ll ans = safe_mod(a[0], m[0]);
    ll lcm = m[0];
    
    for (int i = 1; i < sz(a); ++i) {
        ll a1 = ans, m1 = lcm;
        ll a2 = safe_mod(a[i], m[i]), m2 = m[i];
        
        // Решаем: k1 * m1 - k2 * m2 = a2 - a1
        ll x, y;
        ll g = extgcd(m1, m2, x, y);
        
        if ((a2 - a1) % g != 0) {
            return {-1, -1}; // Противоречие в остатках
        }
        
        // Считаем новый модуль
        ll new_lcm = (m1 / g) * m2;
        
        // Вычисляем коэффициент k1 и новый ответ (используем __int128_t от переполнений)
        ll step = (a2 - a1) / g;
        
        // x масштабируется на step. Берем по модулю (m2/g), чтобы избежать гигантских чисел
        ll k1 = safe_mod((ll)((__int128_t)x * step % (m2 / g)), (m2 / g));
        
        // ans = a1 + k1 * m1;
        ans = safe_mod(a1 + (ll)((__int128_t)k1 * m1 % new_lcm), new_lcm);
        lcm = new_lcm;
    }
    return {ans, lcm};
}