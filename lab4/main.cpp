#include <iostream>
#include <vector>
#include <chrono>

using namespace std;

// функция ищет все подмассивы длины K, у которых сумма элементов равна 0
// на вход подается вектор arr и число K
vector<vector<int>> findZeroSumSubarrays(const vector<int>& arr, int K) {
    int N = arr.size();
    vector<vector<int>> results;

    // защита от дурака
    if (K <= 0 || K > N) return results;

    // перебор всех возможных подмассивов
    for (int i = 0; i <= N - K; i++) {
        int sum = 0;

        // вычисляем сумму элементов подмассива начиная с позиции i
        for (int j = i; j < i + K; j++) {
            sum += arr[j];
        }

        // если сумма равна 0 — запоминаем индексы элементов
        if (sum == 0) {
            vector<int> indices;
            for (int j = i; j < i + K; j++) {
                indices.push_back(j);
            }
            results.push_back(indices);
        }
    }

    return results;
}

// простые тесты для проверки работы программы
void runTests() {
    // тест 1: обычный случай, есть несколько нулевых сумм
    vector<int> arr1 = {1, -1, 2, -2, 3, -3};
    int K1 = 4;
    auto res1 = findZeroSumSubarrays(arr1, K1);
    cout << "Тест 1 (несколько найдено): ";
    for (auto& s : res1) {
        cout << "[";
        for (int idx : s) cout << idx << " ";
        cout << "] ";
    }
    cout << endl;

    // тест 2: все нули
    vector<int> arr2 = {0, 0, 0, 0, 0};
    int K2 = 4;
    auto res2 = findZeroSumSubarrays(arr2, K2);
    cout << "Тест 2 (все нули): ";
    for (auto& s : res2) {
        cout << "[";
        for (int idx : s) cout << idx << " ";
        cout << "] ";
    }
    cout << endl;

    // тест 3: нет подмассивов с нулевой суммой
    vector<int> arr3 = {1, 2, 3, 4, 5};
    int K3 = 4;
    auto res3 = findZeroSumSubarrays(arr3, K3);
    cout << "Тест 3 (нет совпадений): ";
    if (res3.empty()) cout << "не найдено";
    cout << endl;

    // тест 4: массив короче, чем K
    vector<int> arr4 = {1, -1};
    int K4 = 4;
    auto res4 = findZeroSumSubarrays(arr4, K4);
    cout << "Тест 4 (массив меньше K): ";
    if (res4.empty()) cout << "некорректный ввод, подмассивов нет";
    cout << endl;

    // тест 5: отрицательные и положительные значения
    vector<int> arr5 = {-5, 2, 1, 2, 0, 0};
    int K5 = 4;
    auto res5 = findZeroSumSubarrays(arr5, K5);
    cout << "Тест 5 (разные значения): ";
    for (auto& s : res5) {
        cout << "[";
        for (int idx : s) cout << idx << " ";
        cout << "] ";
    }
    cout << endl;
}

int main() {
    // пример для демонстрации работы
    vector<int> arr = {1, -1, 2, -2, 3, -3};
    int K = 4;

    cout << "исходный массив: ";
    for (int x : arr) cout << x << " ";
    cout << "\nK = " << K << endl;

    auto start = chrono::high_resolution_clock::now();

    vector<vector<int>> result = findZeroSumSubarrays(arr, K);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;

    cout << "\nподмассивы длины " << K << ", сумма которых равна 0:\n";
    if (result.empty()) {
        cout << "не найдено\n";
    } else {
        for (auto& s : result) {
            cout << "[";
            for (int idx : s) cout << idx << " ";
            cout << "] ";
        }
        cout << endl;
    }

    cout << "\nвремя выполнения: " << duration.count() << " сек\n";

    cout << "\nтесты:\n";
    runTests();

    return 0;
}


