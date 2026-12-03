string num;
ll dp[20][2]; // dp[pos][tight]
bool visited[20][2];

ll solve(int pos, bool tight, bool started) {
    if (pos == (int)num.size()) return 1;

    if (!tight && visited[pos][started]) 
        return dp[pos][started];

    int limit = tight ? num[pos] - '0' : 9;
    ll res = 0;

    for (int digit = 0; digit <= limit; ++digit) {
        if (digit == 4) continue; // запрещённая цифра

        bool new_tight = tight && (digit == limit);
        bool new_started = started || (digit != 0);

        res += solve(pos + 1, new_tight, new_started);
    }

    if (!tight) {
        dp[pos][started] = res;
        visited[pos][started] = true;
    }

    return res;
}

ll count_without_4(ll N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(visited, false, sizeof(visited));
    return solve(0, true, false);
}
