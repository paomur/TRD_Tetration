#include <bits/stdc++.h>
using namespace std;
// ---------- Kruskal ---------- O(m log m) (сортировка), нужен DSU
const int maxn = 1e5;
int p[maxn], s[maxn], n;
int leader(int v) { return (p[v] == v) ? v : p[v] = leader(p[v]); }
bool unite(int a, int b) {
    a = leader(a), b = leader(b);
    if (a == b) return false;
    if (s[a] > s[b]) swap(a, b);
    s[b] += s[a], p[a] = b;
    return true;
}

struct Edge { int from, to, weight; };
vector<Edge> edges;

long long kruskal() {
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });
    for (int i = 0; i < n; i++) p[i] = i, s[i] = 1;
    long long res = 0;
    for (auto [a, b, w] : edges)
        if (unite(a, b))              // компоненты разные -> добавим ребро (a, b)
            res += w;
    return res;                       // взято < n-1 рёбер -> граф несвязен
}
