#include <bits/stdc++.h>
using namespace std;
// ---------- LCA: двоичные подъёмы ---------- O(n log n) / O(log n)
// g — неориентированное дерево; запуск: up[root][0] = root; dfs(root);
const int maxn = 1e5, logn = 18;      // 2^logn > n
vector<int> g[maxn];
int up[maxn][logn], tin[maxn], tout[maxn], t = 0;

void dfs(int v, int p = -1) {
    for (int l = 1; l < logn; l++)
        up[v][l] = up[up[v][l-1]][l-1];
    tin[v] = t++;
    for (int u : g[v])
        if (u != p) {
            up[u][0] = v;
            dfs(u, v);
        }
    tout[v] = t;
}

bool ancestor(int v, int u) {         // v — предок u (или v == u)
    return tin[v] <= tin[u] && tout[u] <= tout[v];
}

int lca(int v, int u) {
    if (ancestor(v, u)) return v;
    if (ancestor(u, v)) return u;
    for (int l = logn-1; l >= 0; l--)
        if (!ancestor(up[v][l], u))
            v = up[v][l];
    return up[v][0];
}
// минимум на пути: mn[v][l] — min на 2^l рёбрах вверх от v;
// в dfs: mn[u][0] = w(v,u); mn[v][l] = min(mn[v][l-1], mn[up[v][l-1]][l-1])
// запрос: те же подъёмы из v и из u с res = min(res, mn[.][l]), в конце min(res, mn[v][0], mn[u][0])
// (если одна вершина — предок другой, поднимать только вторую)
