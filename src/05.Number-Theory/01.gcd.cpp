// Итеративный расширенный НОД без затрат на рекурсию
ll extgcd(ll a, ll b, ll &x, ll &y) {
    x = 1; y = 0;
    ll x1 = 0, y1 = 1, a1 = a, b1 = b;
    
    while (b1) {
        ll q = a1 / b1;
        
        // Обновляем x и x1
        ll tmp_x = x - q * x1;
        x = x1; x1 = tmp_x;
        
        // Обновляем y и y1
        ll tmp_y = y - q * y1;
        y = y1; y1 = tmp_y;
        
        // Обновляем a1 и b1
        ll tmp_a = a1 - q * b1;
        a1 = b1; b1 = tmp_a;
    }
    return a1; // НОД
}

// Находит обратный элемент к 'a' по модулю 'm'
// Работает, только если НОД(a, m) == 1 (a и m взаимно просты)
ll inverse(ll a, ll m) {
    ll x, y;
    ll g = extgcd(a, m, x, y);
    if (g != 1) {
        return -1; // Обратного элемента не существует
    }
    // x может быть отрицательным, поэтому делаем (x % m + m) % m
    return (x % m + m) % m; 
}

bool solve_diophantine(ll a, ll b, ll c, ll &x, ll &y, ll &g) {
    // Работаем с положительными числами для extgcd
    if (a == 0 && b == 0) {
        if (c == 0) { x = y = 0; g = 0; return true; }
        return false;
    }
    g = extgcd(abs(a), abs(b), x, y);
    if (c % g != 0) {
        return false; // Решения нет
    }
    
    // Масштабируем до C
    x *= c / g;
    y *= c / g;
    
    // Возвращаем правильные знаки
    if (a < 0) x = -x;
    if (b < 0) y = -y;
    
    return true;
}

