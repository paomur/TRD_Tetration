
namespace BitMath {
    // 1. БАЗОВЫЕ ТРЮКИ (BIT HACKS)
    // Эти функции встроены в GCC (Codeforces/Yandex), работают за O(1)
    
    // __builtin_popcount(x)   // Количество включенных битов (для int)
    // __builtin_popcountll(x) // Для long long
    // __builtin_ctz(x)        // Количество нулей в конце (справа). Равно индексу младшего бита!
    // __builtin_clz(x)        // Количество нулей в начале (слева).

    // Выделить самую младшую единицу (например: 10110 -> 00010)
    inline ll lowest_bit(ll x) { return x & -x; }

    // Убрать самую младшую единицу (например: 10110 -> 10100)
    inline ll clear_lowest_bit(ll x) { return x & (x - 1); }

    // Проверка, является ли число степенью двойки
    inline bool is_power_of_two(ll x) { return x && !(x & (x - 1)); }

    // 2. КОД ГРЕЯ (GRAY CODE
    // Перевод обычного числа в код Грея за O(1)
    inline ll bin_to_gray(ll n) {
        return n ^ (n >> 1);
    }

    // Перевод кода Грея обратно в обычное число за O(log(числа битов))
    inline ll gray_to_bin(ll g) {
        ll b = 0;
        for (; g; g >>= 1) {
            b ^= g;
        }
        return b;
    }
    // 3. ПЕРЕБОР ПОДМАСОК (SUBMASKS)
    // Перебирает все подмаски данной маски в порядке убывания (включая 0)
    void iterate_submasks(int mask) {
        int sub = mask;
        do {
            // ... делаем что-то с sub ...
            
            // Магия: вычитаем 1 (инвертируя младшие нули) и обрезаем по исходной маске
            sub = (sub - 1) & mask;
        } while (sub != mask); // Для 0 выражение (0-1)&mask даст mask, цикл остановится
    }
    // 4. АЛГОРИТМ ГОСПЕРА (GOSPER'S HACK)
    // Генерирует все маски длины N, где включено ровно K единиц.
    void gospers_hack(int n, int k) {
        if (k == 0) {
            // Единственная маска - все нули
            int mask = 0;
            return;
        }

        // Стартовая маска: K единиц в самом конце (наименьшее число)
        int mask = (1 << k) - 1; 
        int limit = (1 << n);

        while (mask < limit) {
            // --- ТУТ МЫ ИСПОЛЬЗУЕМ mask ---
            // Например: cout << bitset<6>(mask) << endl;

            // Как получить следующую комбинацию за O(1):
            int c = mask & -mask;                // 1. Младший включенный бит
            int r = mask + c;                    // 2. Прибавляем его. Это сдвинет блок единиц влево.
            
            // 3. Добавляем недостающие единицы в самый конец
            // (r ^ mask) >> 2 - сдвигаем "хвост"
            // / c - сдвигаем вправо на позицию младшего бита. В CP лучше использовать >> ctz
            mask = (((r ^ mask) >> 2) >> __builtin_ctz(mask)) | r;
        }
    }
}
// ПРИМЕРЫ ИСПОЛЬЗОВАНИЯ
void solve() {
    cout << "--- Gray Code for N=3 ---\n";
    for (int i = 0; i < 8; ++i) {
        ll g = BitMath::bin_to_gray(i);
        // bitset нужен только для красивого вывода
        cout << "Dec: " << i << " | Gray: " << bitset<3>(g) << "\n";
    }

    cout << "\n--- Submasks of 101 (binary) ---\n";
    int mask = 5; // 101 в двоичной
    int sub = mask;
    do {
        cout << bitset<3>(sub) << "\n";
        sub = (sub - 1) & mask;
    } while (sub != mask);

    cout << "\n--- Gosper's Hack: C(6, 3) ---\n";
    // Перебор всех масок из 6 бит, где ровно 3 бита включены (6 choose 3 = 20)
    int n = 6, k = 3;
    int cur_mask = (1 << k) - 1;
    while (cur_mask < (1 << n)) {
        cout << bitset<6>(cur_mask) << "\n";
        
        int c = cur_mask & -cur_mask;
        int r = cur_mask + c;
        cur_mask = (((r ^ cur_mask) >> 2) >> __builtin_ctz(cur_mask)) | r;
    }
}
