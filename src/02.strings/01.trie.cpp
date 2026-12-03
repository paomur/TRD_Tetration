#include <bits/stdc++.h>
using namespace std;
// ---------- Бор (префиксное дерево) ---------- O(|s|) на операцию, память O(sum|s| * k)
const int k = 26;                     // строчные латинские буквы

struct Vertex {
    Vertex* to[k] = {0};              // нулевой указатель — перехода нет
    bool terminal = 0;
};

Vertex *root = new Vertex();

void add_string(const string &s) {
    Vertex *v = root;
    for (char ch : s) {
        int c = ch - 'a';             // число от 0 до 25
        if (!v->to[c])
            v->to[c] = new Vertex();
        v = v->to[c];
    }
    v->terminal = true;
}

bool find(const string &s) {
    Vertex *v = root;
    for (char ch : s) {
        int c = ch - 'a';
        if (!v->to[c])
            return false;
        v = v->to[c];
    }
    return v->terminal;
}

// ленивое удаление: снимаем пометку терминальности, вершины остаются
bool erase(const string &s) {
    Vertex *v = root;
    for (char ch : s) {
        int c = ch - 'a';
        if (!v->to[c])
            return false;             // слова нет
        v = v->to[c];
    }
    bool was = v->terminal;
    v->terminal = false;
    return was;
}
// много слов / мало памяти: вершины в массиве, to[maxn][k] с номерами вместо указателей
