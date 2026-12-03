#include <bits/stdc++.h>
using namespace std;
// ---------- Цикл в ориентированном графе ---------- O(n + m)
// used из неориентированной версии не годится (перекрёстные рёбра), нужны цвета:
// 0 — не были, 1 — в стеке рекурсии, 2 — вышли. Ребро в вершину цвета 1 = цикл
const int maxn = 1e5;
vector<int> g[maxn];
int color[maxn], p[maxn], cycle_start = -1, cycle_end, n;

bool dfs(int v) {
    color[v] = 1;
    for (int u : g[v]) {
        if (color[u] == 0) {
            p[u] = v;
            if (dfs(u)) return true;
        } else if (color[u] == 1) {
            cycle_end = v, cycle_start = u;
            return true;
        }
    }
    color[v] = 2;
    return false;
}

vector<int> find_cycle() {            // пустой, если цикла нет (граф — DAG)
    for (int v = 0; v < n; v++)
        if (color[v] == 0 && dfs(v)) {
            vector<int> c;
            for (int x = cycle_end; x != cycle_start; x = p[x])
                c.push_back(x);
            c.push_back(cycle_start);
            reverse(c.begin(), c.end());
            return c;                 // cycle_start -> ... -> cycle_end -> cycle_start
        }
    return {};
}
