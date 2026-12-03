#include <bits/stdc++.h>
using namespace std;
// ---------- Bellman-Ford ---------- O(nm), отрицательные веса (на algorithmica нет)
struct Edge { int from, to, weight; };
vector<Edge> edges;
int n;

// возвращает true, если из s достижим отрицательный цикл
bool bellman_ford(int s, vector<long long>& d) {
    d.assign(n, 1e18);
    d[s] = 0;
    for (int i = 0; i < n; i++) {
        bool changed = false;
        for (auto [a, b, w] : edges)
            if (d[a] < 1e18 && d[b] > d[a] + w)
                d[b] = d[a] + w, changed = true;
        if (!changed) return false;
    }
    return true;   // на n-й фазе что-то изменилось
}
// d[v] корректно, если v не достижима из отрицательного цикла.
// Сам цикл: запомнить вершину x, изменённую на n-й фазе, и предков p[];
// n раз x = p[x] (попадаем в цикл), затем идти по p[] до повторения x.
