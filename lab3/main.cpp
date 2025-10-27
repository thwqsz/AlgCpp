#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
using namespace std;

// функция нормализации массива (масштабирование от 0 до 1)
vector<double> minmax_scaler(const vector<double>& arr) {
    if (arr.empty()) {
        cout << "пустой массив" << endl;
        return {};
    }
    double min_val = *min_element(arr.begin(), arr.end());
    double max_val = *max_element(arr.begin(), arr.end());
    // если все значения одинаковые
    if (min_val == max_val) {
        cout << "все значения одинаковые" << endl;
        return vector<double>(arr.size(), 0.0);
    }
    vector<double> res;
    res.reserve(arr.size());
    for (double x : arr) {
        res.push_back((x - min_val) / (max_val - min_val));
    }

    return res;
}

// тесты
void tests() {
    // обычный случай
    {
        vector<double> a = {1, 100, 1000001, 2};
        auto r = minmax_scaler(a);
        cout << "тест 1: ";
        for (double x : r) cout << x << " ";
        cout << endl;
    }
    // все одинаковые
    {
        vector<double> a = {5, 5, 5, 5};
        auto r = minmax_scaler(a);
        cout << "тест 2: ";
        for (double x : r) cout << x << " ";
        cout << endl;
    }
    // пустой массив
    {
        vector<double> a = {};
        auto r = minmax_scaler(a);
        cout << "тест 3: размер " << r.size() << endl;
    }
}

int main() {
    vector<double> arr = {1, 100, 1000001, 2};

    cout << "исходный массив: ";
    for (auto x : arr) cout << x << " ";
    cout << endl;

    vector<double> scaled = minmax_scaler(arr);

    cout << "результат: ";
    for (auto x : scaled) cout << x << " ";
    cout << endl;

    tests();

    return 0;
}

/*
память: O(N)
каждый элемент double = 8 байт
всего ~16*N байт (вход + результат)
сложность: O(N)
*/
