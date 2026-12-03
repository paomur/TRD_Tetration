
using matrix = vvl;

// Умножение двух матриц: A * B
matrix mul(const matrix& A, const matrix& B) {
    int n = sz(A);
    int m = sz(B[0]);
    int p = sz(B);           // A: n×p, B: p×m

    matrix C(n, vl(m, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k < p; ++k) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

// Возведение матрицы в степень (бинарное возведение)
matrix pow_matrix(matrix base, ll exp) {
    int n = sz(base);
    matrix result(n, vl(n, 0));
    
    // Единичная матрица
    for (int i = 0; i < n; ++i) result[i][i] = 1;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = mul(result, base);
        }
        base = mul(base, base);
        exp /= 2;
    }
    return result;
}

// ====================== Fibonacci через матрицу ======================

/*
    Линейное ДП:
        F(n) = F(n-1) + F(n-2)
    
    В матричном виде:
    
          | F(n)   |     | 1 1 |   | F(n-1) |
          | F(n-1) |  =  | 1 0 | * | F(n-2) |
    
    Поэтому базовая матрица перехода M = {{1,1}, {1,0}}
    
    Тогда:
          | F(n)   |     | 1 1 |^(n-1)   | F(1) |
          | F(n-1) |  =  | 1 0 |       * | F(0) |
*/

ll fib(ll n) {
    if (n == 0) return 0;
    if (n == 1 || n == 2) return 1;

    matrix base = {{1, 1},
                   {1, 0}};

    matrix powered = pow_matrix(base, n - 1);

    // powered[0][0] * F(1) + powered[0][1] * F(0)
    ll ans = (powered[0][0] * 1 + powered[0][1] * 0) % MOD;
    return ans;
}

