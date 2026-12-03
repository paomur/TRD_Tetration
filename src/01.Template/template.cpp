Шаблон кода:
```c++
#include <bits/stdc++.h>

#define ll long long // или using ll long long или typedef long long ll 
#define vl vector<ll>
#define vvl vector<vl>
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define endl '\n'
using namespace std;

const ll MOD = 1e9+7; // с большой

void give_ans(int x, int y, int z){ // snake_case
    for (int i = 0; i < x; ++i){ // аккуратно с ++i и i++ но ++i лучше
        for (int j = 0; j < y; ++j){
            for (int k = 0; k < z;++k){
                //  код
            }
        }
    }
}

void solve(){ // основной код тут
    int x;
    cin >> x;
    while (x--){ // { на этой строчке, {} -- всегда, и не в одну строку
        if (x == 1){
            cout << "Почти" << endl;
        }
        else{
            cout << x << endl;
        }

    }
    
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
//  cin >> t;
    while (t--){
        solve(); 
    }
    return 0;
}
```