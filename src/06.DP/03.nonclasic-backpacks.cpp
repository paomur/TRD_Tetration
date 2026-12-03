
// ============================================================================
// 1. НЕОГРАНИЧЕННЫЙ РЮКЗАК (Unbounded Knapsack)
// ============================================================================
// Можно брать каждый предмет неограниченное количество раз
// Асимптотика: O(n * W)
ll unbounded_knapsack(int n, int W, vl& w, vl& v) {
    vl dp(W + 1, 0);
    
    for (int i = 0; i < n; ++i) {
        for (int j = w[i]; j <= W; ++j) {           // проход слева направо
            dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
        }
    }
    return *max_element(all(dp));
}


// ============================================================================
// 2. ОГРАНИЧЕННЫЙ РЮКЗАК (Bounded Knapsack)
// ============================================================================
// У каждого предмета есть ограниченное количество (cnt)
// Асимптотика: O(n * W * min(cnt, W/w))
ll bounded_knapsack(int n, int W) {
    vl dp(W + 1, 0);
    
    for (int i = 0; i < n; ++i) {
        int wt, val, cnt;
        cin >> wt >> val >> cnt;
        
        for (int j = W; j >= wt; --j) {
            for (int k = 1; k <= cnt && k * wt <= j; ++k) {
                dp[j] = max(dp[j], dp[j - k * wt] + k * (ll)val);
            }
        }
    }
    return *max_element(all(dp));
}


// ============================================================================
// 3. PARTITION / EQUAL SUBSET SUM
// ============================================================================
// Можно ли разбить множество на две части с одинаковой суммой
// Асимптотика: O(n * S/2), где S — сумма всех элементов
bool can_partition(int n) {
    vl a(n);
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
    }
    
    if (total % 2 != 0) return false;
    
    int target = total / 2;
    vl dp(target + 1, 0);
    dp[0] = 1;
    
    for (int i = 0; i < n; ++i) {
        for (int j = target; j >= a[i]; --j) {
            dp[j] |= dp[j - a[i]];
        }
    }
    return dp[target];
}


// ============================================================================
// 4. COIN CHANGE — Минимум монет + Количество способов
// ============================================================================
// Асимптотика: O(n * W) для обеих задач
pair<ll, ll> coin_change(int n, int W) {
    vl coin(n);
    for (int i = 0; i < n; ++i) cin >> coin[i];
    
    // Минимум монет
    vl dp_min(W + 1, INF);
    dp_min[0] = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = coin[i]; j <= W; ++j) {
            if (dp_min[j - coin[i]] != INF)
                dp_min[j] = min(dp_min[j], dp_min[j - coin[i]] + 1);
        }
    }
    
    // Количество способов
    vl dp_ways(W + 1, 0);
    dp_ways[0] = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = coin[i]; j <= W; ++j) {
            dp_ways[j] = (dp_ways[j] + dp_ways[j - coin[i]]) % MOD;
        }
    }
    
    ll min_coins = (dp_min[W] == INF ? -1 : dp_min[W]);
    return {min_coins, dp_ways[W]};
}


// ============================================================================
// 5. МНОГОМЕРНЫЙ РЮКЗАК (2 измерения: вес + объём)
// ============================================================================
// Асимптотика: O(n * W * V)
ll multidimensional_knapsack(int n, int W, int V) {
    vvl dp(W + 1, vl(V + 1, 0));
    
    for (int i = 0; i < n; ++i) {
        int wt, vol, val;
        cin >> wt >> vol >> val;
        
        for (int j = W; j >= wt; --j) {
            for (int k = V; k >= vol; --k) {
                dp[j][k] = max(dp[j][k], dp[j - wt][k - vol] + val);
            }
        }
    }
    
    ll ans = 0;
    for (int j = 0; j <= W; ++j)
        for (int k = 0; k <= V; ++k)
            ans = max(ans, dp[j][k]);
    
    return ans;
}
