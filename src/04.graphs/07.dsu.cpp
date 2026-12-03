#include <bits/stdc++.h>
using namespace std;
// ---------- DSU ---------- сжатие путей + весовая эвристика, O(α(n))
const int maxn = 1e5;
int p[maxn], s[maxn];

void init(int n) {
    for (int i = 0; i < n; i++)
        p[i] = i, s[i] = 1;
}

int leader(int v) {
    return (p[v] == v) ? v : p[v] = leader(p[v]);
}

bool unite(int a, int b) {            // false, если уже в одном множестве
    a = leader(a), b = leader(b);
    if (a == b) return false;
    if (s[a] > s[b])
        swap(a, b);
    s[b] += s[a];
    p[a] = b;
    return true;
}
// размер множества v: s[leader(v)]
