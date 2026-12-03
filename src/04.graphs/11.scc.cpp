#include <bits/stdc++.h>
using namespace std;
// ---------- SCC: Косарайю ---------- O(n + m)
// g — граф, t — транспонированный. component[v] от 1; номера в топ. порядке
// (ребро конденсации идёт из меньшего номера в больший)
const int maxn = 1e5;
vector<int> g[maxn], t[maxn], order;
bool used[maxn];
int component[maxn], cnt_components = 0, n;

void dfs1(int v) {                    // топологическая сортировка
    used[v] = true;
    for (int u : g[v])
        if (!used[u])
            dfs1(u);
    order.push_back(v);
}

void dfs2(int v) {                    // маркировка компоненты
    component[v] = cnt_components;
    for (int u : t[v])
        if (component[u] == 0)
            dfs2(u);
}

void scc() {
    for (int v = 0; v < n; v++)
        for (int u : g[v])
            t[u].push_back(v);
    for (int i = 0; i < n; i++)
        if (!used[i])
            dfs1(i);
    reverse(order.begin(), order.end());
    for (int v : order)
        if (component[v] == 0)
            cnt_components++, dfs2(v);
}
// конденсация: для ребра v->u при component[v] != component[u]
// ребро component[v] -> component[u] (дубли убрать sort + unique)
