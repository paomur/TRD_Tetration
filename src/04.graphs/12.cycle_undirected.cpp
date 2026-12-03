#include <bits/stdc++.h>
using namespace std;
// ---------- Цикл в неориентированном графе ---------- O(n + m)
// возвращает -1 или вершину начала цикла; вершины цикла копятся в cyc
// NB: u != p не ловит кратные рёбра — для них хранить номер ребра и сравнивать его
const int maxn = 1e5;
vector<int> g[maxn], cyc;
bool used[maxn];
int n;

int dfs(int v, int p = -1) {
    if (used[v])
        return v;
    used[v] = true;
    for (int u : g[v]) {
        if (u != p) {
            int k = dfs(u, v);
            if (k == -2) return -2;   // цикл уже собран
            if (k != -1) {
                cyc.push_back(v);
                return k == v ? -2 : k;
            }
        }
    }
    return -1;
}
// по всем компонентам:
// for (int v = 0; v < n; v++) if (!used[v] && dfs(v) == -2) { /* цикл в cyc */ break; }
