#include <iostream>
#include <vector>
#include <cassert>
#include <chrono>
using namespace std;

// делим массив на две части вокруг опорного элемента
int partition(vector<int>& a, int low, int high) {
    int pivot = a[high]; // опорный элемент (последний)
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (a[j] < pivot) {
            ++i;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1; // возвращаем индекс опорного
}

// рекурсивная быстрая сортировка
void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int p = partition(a, low, high);
        quickSort(a, low, p - 1);   // сортируем левую часть
        quickSort(a, p + 1, high);  // сортируем правую часть
    }
}

void test() {
    vector<int> v = {10, 7, 8, 9, 1, 5};
    quickSort(v, 0, (int)v.size() - 1);
    assert(is_sorted(v.begin(), v.end()));
    cout << "quicksort ok\n";
}

int main() {
    test();

    vector<int> data(100000);
    srand(42);
    for (auto& x : data) x = rand() % 100000;

    auto start = chrono::high_resolution_clock::now();
    quickSort(data, 0, (int)data.size() - 1);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> t = end - start;
    cout << "quicksort time: " << t.count() << " sec\n";
}

/*
анализ:
- время:
  средний случай: O(N log N)
  худший (если массив уже отсортирован и pivot всегда крайний): O(N²)
  лучший (равномерное деление): O(N log N)
- память:
  массив хранится вектором: N * sizeof(int)
  рекурсия даёт стек глубиной log N → примерно log₂(N) * (адреса + переменные)
  например, при N=100000 глубина ~17, каждая активация ~40 байт → ≈ 680 байт
  доп. память: O(log N)
*/
