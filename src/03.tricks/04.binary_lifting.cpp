#include <bits/stdc++.h>
using namespace std;

// Двоичные подъёмы
// up[k][v] - предок v на расстоянии 2^k (корень указывает сам на себя)
const int N = 1e5 + 5, LOG = 17; // 2^LOG > N
vector<int> g[N];
int up[LOG + 1][N];
void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k <= LOG; k++) up[k][v] = up[k - 1][up[k - 1][v]];
    for (int u : g[v]) if (u != p) dfs(u, v);
}
int kth_anc(int v, int k) { // k-й предок (если k больше глубины - корень)
    for (int i = 0; i <= LOG; i++)
        if (k >> i & 1) v = up[i][v];
    return v;
}
// вызов: dfs(root, root);  (root = 1)
