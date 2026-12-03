#include <bits/stdc++.h>
using namespace std;
// ---------- 0-k BFS ---------- O(k n + m), веса от 0 до k
// q[d] — вершины на расстоянии d (+ устаревшие). Непусто не больше k+1 очередей подряд,
// поэтому хватает k+1 очередей по модулю (k+1)
// (на algorithmica версия 1-k с maxd очередями и перепутанным знаком релаксации)
const int maxn = 1e5, inf = 1e9;
vector<pair<int,int>> g[maxn];        // g[v] = {u, w}, 0 <= w <= k
int n;

vector<int> bfs0k(int s, int k) {
    vector<int> d(n, inf);
    d[s] = 0;
    vector<queue<int>> q(k + 1);
    q[0].push(s);
    int cnt = 1;                      // сколько всего элементов в очередях
    for (int dist = 0; cnt > 0; dist++) {
        queue<int>& cur = q[dist % (k + 1)];
        while (!cur.empty()) {
            int v = cur.front();
            cur.pop(), cnt--;
            if (d[v] != dist)         // устаревшая запись
                continue;
            for (auto [u, w] : g[v]) {
                if (d[u] > d[v] + w) {
                    d[u] = d[v] + w;
                    q[d[u] % (k + 1)].push(u), cnt++;
                }
            }
        }
    }
    return d;
}
