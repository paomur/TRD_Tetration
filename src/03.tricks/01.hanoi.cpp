#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

namespace Hanoi {

    // 1. ПРОСТАЯ ВЕРСИЯ (СИМУЛЯЦИЯ)
    // Печатает все ходы для переноса n дисков.
    // Работает за O(2^N). Использовать только для N <= 20.
    void print_moves(int n, int from, int to, int aux) {
        if (n == 0) return;
        print_moves(n - 1, from, aux, to);
        cout << "Move disk " << n << " from " << from << " to " << to << "\n";
        print_moves(n - 1, aux, to, from);
    }

    // 2. K-Й ХОД ЗА O(1) (БИТОВАЯ МАГИЯ)
    // Какая тарелка двигается на K-м шаге? (K в 1-индексации)
    int moved_disk(ll k) {
        return __builtin_ctzll(k) + 1;
    }

    // Откуда и куда перекладывают тарелку на K-м шаге при переносе всей башни 1 -> 3
    pair<int, int> kth_step_details(ll k, int n) {
        int disk = moved_disk(k);
        // Количество раз, которое этот диск УЖЕ был перемещен до шага K
        ll moves_count = k >> disk; 

        int dir; // Направление: 1 (вправо: 1->2->3->1), 2 (влево: 1->3->2->1)
        if ((n % 2) == (disk % 2)) dir = 1; // Одинаковая четность с N двигается вправо
        else dir = 2;                       // Разная четность двигается влево

        // Стержни нумеруются 0, 1, 2. Изначально все на 0.
        int from = (moves_count * dir) % 3;
        int to = ((moves_count + 1) * dir) % 3;
        return {from + 1, to + 1}; // Возвращаем в 1-индексации (1, 2, 3)

    // 3. ПЕРЕХОД ИЗ ПРОИЗВОЛЬНОГО СОСТОЯНИЯ ЗА O(N)
    // pos[1..n] - на каких стержнях (1,2,3) сейчас лежат диски.
    // Возвращает минимальное число ходов, чтобы собрать все диски на target_peg.
    ll cost_to_peg(int n, int target_peg, const vector<int>& pos) {
        if (n == 0) return 0;
        if (pos[n] == target_peg) {
            // Самый большой диск на месте, не трогаем его
            return cost_to_peg(n - 1, target_peg, pos);
        } else {
            // Диск не на месте. Собираем N-1 дисков на вспомогательный стержень
            int aux = 6 - pos[n] - target_peg;
            // 1 ход для перемещения N + (2^{N-1} - 1) ходов на перемещение башни N-1
            // Итого: cost + 2^{N-1}
            return cost_to_peg(n - 1, aux, pos) + (1LL << (n - 1));
        }
    }

    // 4. ЦИКЛИЧЕСКИЕ ХАНОЙСКИЕ БАШНИ (Только по часовой стрелке)
    // Возвращает {A, B}, где:
    // A - ходов для сдвига всей башни на 1 стержень вправо (1 -> 2)
    // B - ходов для сдвига всей башни на 2 стержня вправо (1 -> 3)
    pair<ll, ll> cyclic_hanoi(int n, ll mod = 1e9 + 7) {
        ll A = 0, B = 0; // Для 0 дисков нужно 0 ходов
        for (int i = 1; i <= n; ++i) {
            ll next_A = (2 * B + 1) % mod;
            ll next_B = (2 * B + A + 2) % mod;
            A = next_A;
            B = next_B;
        }
        return {A, B};
    }

    // 5. МНОГОСТЕРЖНЕВЫЕ БАШНИ (K=4, Фрейм-Стюарт)
    // Возвращает мин. число ходов для N дисков при наличии 4 стержней.
    // Сложность O(N^2), но ходов получается O(2^{sqrt(2N)}).
    ll four_pegs_dp(int n) {
        vector<ll> dp(n + 1, 0);
        dp[0] = 0;
        dp[1] = 1;
        for (int i = 2; i <= n; ++i) {
            dp[i] = 2e18; // Бесконечность
            for (int j = 1; j < i; ++j) {
                // dp[j] - перенести верхние j дисков на один из 4-х стержней
                // (1LL << (i - j)) - 1 - перенести оставшиеся (i-j) дисков используя 3 стержня
                // dp[j] - перенести верхние j дисков на целевой стержень
                ll cost = 2 * dp[j] + (1LL << (i - j)) - 1;
                dp[i] = min(dp[i], cost);
            }
        }
        return dp[n];
    }
}

// ПРИМЕР ИСПОЛЬЗОВАНИЯ В SOLVE()
void solve() {
    cout << "--- 1. Basic Simulation (N=3) ---\n";
    Hanoi::print_moves(3, 1, 3, 2);

    cout << "\n--- 2. K-th Move Math (N=3, K=6) ---\n";
    ll k = 6;
    int disk = Hanoi::moved_disk(k);
    auto [from, to] = Hanoi::kth_step_details(k, 3);
    cout << "On step " << k << ", disk " << disk << " moves from " << from << " to " << to << "\n";

    cout << "\n--- 3. Cost from Arbitrary State (N=3) ---\n";
    // Допустим, диски лежат на стержнях: 1-й на 2, 2-й на 3, 3-й на 1
    // Индексация 1-based, поэтому pos[0] пустой.
    vector<int> pos = {0, 2, 3, 1}; 
    ll cost = Hanoi::cost_to_peg(3, 3, pos);
    cout << "Moves to gather all disks on peg 3: " << cost << "\n";

    cout << "\n--- 4. Cyclic Hanoi (N=3) ---\n";
    auto [A, B] = Hanoi::cyclic_hanoi(3);
    cout << "Moves to shift 1 peg right: " << A << "\n";
    cout << "Moves to shift 2 pegs right: " << B << "\n";

    cout << "\n--- 5. Frame-Stewart (4 Pegs, N=10) ---\n";
    // На 3 стержнях это было бы 2^10 - 1 = 1023. На 4 стержнях быстрее.
    cout << "Moves for 10 disks on 4 pegs: " << Hanoi::four_pegs_dp(10) << "\n";
}

int main() {
    solve();
    return 0;
}