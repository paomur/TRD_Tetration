// n*n
    int n;
    cin >> n;
    vl a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    
    vl dp(n, 1);
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (a[j] < a[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }
    
    cout << *max_element(all(dp)) << endl;
// n log n
    int n;
    cin >> n;
    vl a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    
    vl tails;
    tails.reserve(n);
    
    for (int i = 0; i < n; ++i) {
        auto it = lower_bound(all(tails), a[i]);
        if (it == tails.end()) {
            tails.pb(a[i]);
        } else {
            *it = a[i];
        }
    }
    
    cout << sz(tails) << endl;