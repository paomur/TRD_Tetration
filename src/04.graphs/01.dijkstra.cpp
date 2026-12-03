#include <bits/stdc++.h>
using namespace std;
// ---------- Dijkstra (heap) ---------- O(m log n), веса >= 0
const int maxn = 1e5, inf = 1e9;      // при больших весах -> long long, inf = 1e18
vector<pair<int,int>> g[maxn];        // g[v] = {u, w}
int n, p[maxn];

vector<int> dijkstra(int s) {
    vector<int> d(n, inf);
    d[s] = 0;
    using Pair = pair<int, int>;
    priority_queue<Pair, vector<Pair>, greater<Pair>> q;
    q.push({0, s});
    while (!q.empty()) {
        auto [cur_d, v] = q.top();
        q.pop();
        if (cur_d > d[v])
            continue;
        for (auto [u, w] : g[v]) {
            if (d[u] > d[v] + w) {
                d[u] = d[v] + w;
                p[u] = v;             // для восстановления пути
                q.push({d[u], u});
            }
        }
    }
    return d;
}
// путь до v (с конца): while (v != s) { cout << v << endl; v = p[v]; } cout << s << endl;

// ---------- Dijkstra O(n^2) ---------- для плотных графов (m ~ n^2)
vector<int> dijkstra_dense(int s) {
    vector<int> d(n, inf), a(n, 0);
    d[s] = 0;
    for (int i = 0; i < n; i++) {
        int v = -1;
        for (int u = 0; u < n; u++)
            if (!a[u] && (v == -1 || d[u] < d[v]))
                v = u;
        if (d[v] == inf) break;       // остальные недостижимы
        a[v] = true;
        for (auto [u, w] : g[v])
            d[u] = min(d[u], d[v] + w);
    }
    return d;
}
