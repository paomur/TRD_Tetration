#include <bits/stdc++.h>
using namespace std;
// ---------- Кратчайшие пути в DAG ---------- O(n + m)
// t[v] = входящие рёбра {откуда, вес}; вершины пронумерованы в топ. порядке, старт = 0
// (иначе сначала топсорт и идти по order). Самый длинный путь: max и -inf
const int maxn = 1e5, inf = 1e9;
vector<pair<int,int>> t[maxn];
int n, p[maxn];

vector<int> dag_paths() {
    vector<int> d(n, inf);
    d[0] = 0;
    for (int v = 1; v < n; v++)
        for (auto [u, w] : t[v])
            if (d[u] != inf && d[u] + w < d[v]) {
                d[v] = d[u] + w;
                p[v] = u;
            }
    return d;
}
// путь: while (v != 0) { cout << v << endl; v = p[v]; }
