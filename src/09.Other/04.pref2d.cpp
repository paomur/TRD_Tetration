// Создание 2D-префиксной суммы (0-индексация, pref имеет размер (n+1) x (m+1))
vvl pref(n + 1, vl(m + 1, 0));
for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j)
        pref[i+1][j+1] = a[i][j] + pref[i][j+1] + pref[i+1][j] - pref[i][j];

// Сумма подпрямоугольника с углами (x1,y1) и (x2,y2) включительно, 0-индексация
auto get = [&](int x1, int y1, int x2, int y2) -> ll {
    return pref[x2+1][y2+1] - pref[x1][y2+1] - pref[x2+1][y1] + pref[x1][y1];
};