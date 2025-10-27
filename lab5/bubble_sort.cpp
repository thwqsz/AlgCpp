#include <iostream>
#include <vector>
#include <cassert>
#include <chrono>
using namespace std;

// простая пузырьковая сортировка
// идём по массиву, сравниваем соседей и меняем, если стоят не по порядку
// после каждого прохода "самый большой" элемент оказывается в конце
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false; // флаг, чтобы не бегать зря, если всё уже отсортировано
        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]); // просто меняем местами
                swapped = true;
            }
        }
        if (!swapped) break; // если перестановок не было — всё готово
    }
}

void test() {
    vector<int> v = {5, 3, 2, 4, 1};
    bubbleSort(v);
    assert(is_sorted(v.begin(), v.end()));
    cout << "bubblesort ok\n";
}

int main() {
    test();

    vector<int> data(1000);
    srand(42);
    for (auto& x : data) x = rand() % 1000;

    auto start = chrono::high_resolution_clock::now();
    bubbleSort(data);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> t = end - start;
    cout << "bubblesort time: " << t.count() << " sec\n";
}

/*
анализ:
- время:
  худший случай: O(N²) — два вложенных цикла по n элементов
  лучший случай (уже отсортировано): O(N)
- память:
  вектор занимает N * sizeof(int) байт, доп. память — только переменные i, j, swapped (~3 * 4 байта)
  итого доп. память: ≈ 12 байт = O(1)
*/
