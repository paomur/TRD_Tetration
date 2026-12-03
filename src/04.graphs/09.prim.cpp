#include <bits/stdc++.h>
using namespace std;
// ---------- Prim O(n^2) ---------- для плотных графов
const int maxn = 1e5, inf = 1e9;
vector<pair<int,int>> g[maxn];        // g[v] = {u, w}, неориентированный
int n;

long long prim() {
    vector<int> min_edge(n, inf), best_edge(n, -1);
    vector<bool> used(n);
    min_edge[0] = 0;
    long long res = 0;
    for (int i = 0; i < n; i++) {
        int v = -1;
        for (int u = 0; u < n; u++)
            if (!used[u] && (v == -1 || min_edge[u] < min_edge[v]))
                v = u;
        // min_edge[v] == inf -> граф несвязен
        used[v] = 1;
        res += min_edge[v];           // ребро (v, best_edge[v]), если v != 0
        for (auto [u, w] : g[v])
            if (!used[u] && w < min_edge[u]) {
                min_edge[u] = w;
                best_edge[u] = v;
            }
    }
    return res;
}

// ---------- Prim O(m log n) ---------- для разреженных графов
long long prim_heap() {
    vector<int> d(n, inf);
    vector<bool> used(n);
    set<pair<int,int>> q;
    d[0] = 0;
    q.insert({0, 0});
    long long res = 0;
    while (q.size()) {
        auto [w0, v] = *q.begin();
        q.erase(q.begin());
        used[v] = 1;
        res += w0;
        for (auto [u, w] : g[v]) {
            if (!used[u] && w < d[u]) {
                q.erase({d[u], u});
                d[u] = w;
                q.insert({d[u], u});
            }
        }
    }
    return res;
}
