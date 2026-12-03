#include <bits/stdc++.h>
using namespace std;
// ---------- Floyd-Warshall ---------- O(n^3) (на algorithmica нет)
// dist[i][i] = 0, нет ребра = INF, кратные рёбра -> min
// отрицательный цикл через i <=> после работы dist[i][i] < 0
const long long INF = 1e18;
long long dist[500][500];
int n;

void floyd() {
    for (int k = 0; k < n; k++)       // k — внешний цикл!
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
}
// путь i -> j через (i, j) из отр. цикла есть, если для какого-то t: dist[i][t] < INF, dist[t][j] < INF, dist[t][t] < 0
// транзитивное замыкание: то же с bool, reach[i][j] |= reach[i][k] & reach[k][j]
