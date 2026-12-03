    int n, W;
    cin >> n >> W;
    
    vl w(n), v(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i] >> v[i];
    }
    
    vl dp(W + 1, 0);
    
    for (int i = 0; i < n; ++i) {
        for (int j = W; j >= w[i]; --j) {
            dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
        }
    }
    
    ll ans = 0;
    for (int j = 0; j <= W; ++j) {
        ans = max(ans, dp[j]);
    }
    
    cout << ans << endl;