#include <bits/stdc++.h>
using namespace std;
// ---------- 0-1 BFS ---------- O(n + m), веса 0 и 1
const int maxn = 1e5, inf = 1e9;
vector<pair<int,int>> g[maxn];        // g[v] = {u, w}, w in {0, 1}
int n;

// NB: на algorithmica условие d[u] == -1 — ошибка, нужна релаксация
vector<int> bfs01(int s) {
    vector<int> d(n, inf);
    d[s] = 0;
    deque<int> q;
    q.push_back(s);
    while (!q.empty()) {
        int v = q.front();
        q.pop_front();
        for (auto [u, w] : g[v]) {
            if (d[u] > d[v] + w) {
                d[u] = d[v] + w;
                if (w == 0)
                    q.push_front(u);
                else
                    q.push_back(u);
            }
        }
    }
    return d;
}
