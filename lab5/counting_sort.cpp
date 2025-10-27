#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <chrono>
using namespace std;

// сортировка подсчётом
// считаем сколько раз встречается каждое число, потом записываем обратно по порядку
void countingSort(vector<int>& a) {
    if (a.empty()) return;

    int minVal = *min_element(a.begin(), a.end());
    int maxVal = *max_element(a.begin(), a.end());
    int range = maxVal - minVal + 1;

    vector<int> count(range, 0); // создаём массив счётчиков

    for (int x : a)
        count[x - minVal]++; // считаем сколько раз встречается каждое значение

    int idx = 0;
    for (int i = 0; i < range; ++i) {
        while (count[i]-- > 0)
            a[idx++] = i + minVal; // восстанавливаем отсортированный массив
    }
}

void test() {
    vector<int> v = {4, 2, 2, 8, 3, 3, 1};
    countingSort(v);
    assert(is_sorted(v.begin(), v.end()));
    cout << "countingsort ok\n";
}

int main() {
    test();

    vector<int> data(1000000);
    srand(42);
    for (auto& x : data) x = rand() % 10000; // диапазон значений небольшой (k << N)

    auto start = chrono::high_resolution_clock::now();
    countingSort(data);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> t = end - start;
    cout << "countingsort time: " << t.count() << " sec\n";
}

/*
анализ:
- время:
  проход по массиву N раз для подсчёта + проход по диапазону K для восстановления
  итого: O(N + K)
- память:
  основной массив: N * sizeof(int)
  вспомогательный массив count: K * sizeof(int)
  при K << N (например, 10_000 и N=1_000_000) → count ~ 40 КБ
  итог: O(K)
*/
