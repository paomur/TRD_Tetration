#include <bits/stdc++.h>
using namespace std;
// ---------- Префикс-функция ---------- O(n)
// p[i] — длина наибольшего собственного префикса s[0..i], совпадающего с его суффиксом
vector<int> prefix_function(string s) {
    int n = (int) s.size();
    vector<int> p(n, 0);
    for (int i = 1; i < n; i++) {
        // префикс-функция точно не больше этого значения + 1
        int cur = p[i - 1];
        // уменьшаем cur, пока новый символ не сматчится
        while (s[i] != s[cur] && cur > 0)
            cur = p[cur - 1];
        // здесь либо s[i] == s[cur], либо cur == 0
        if (s[i] == s[cur])
            p[i] = cur + 1;
    }
    return p;
}

// поиск s в t (КМП): префикс-функция от s + "#" + t, '#' не встречается в строках
// вхождение заканчивается в t[i - |s| - 1], если p[i] == |s|
vector<int> find_all(const string &s, const string &t) {
    vector<int> p = prefix_function(s + "#" + t), res;
    int m = s.size();
    for (int i = m + 1; i < (int) p.size(); i++)
        if (p[i] == m)
            res.push_back(i - 2 * m);  // индекс начала вхождения в t
    return res;
}
