#include <iostream>
#include <vector>
#include <cstdlib>  // для rand()
#include <ctime>    // для srand()

using namespace std;

// функция для генерации и тестирования таблицы смежности
void runTest(int N) {
    cout << "\nТест для N = " << N << "\n";

    // создаём таблицу смежности N×N
    vector<vector<int>> matrix(N, vector<int>(N, 0));
    srand(time(nullptr)); // чтобы при каждом запуске были разные результаты

    // заполняем матрицу случайными 0 и 1 (кроме диагонали)
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i != j)
                matrix[i][j] = rand() % 2;
        }
    }

    // вывод матрицы (для маленьких тестов)
    if (N <= 10) {
        cout << "\nТаблица смежности:\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j)
                cout << matrix[i][j] << " ";
            cout << endl;
        }
    }

    // считаем количество связей для каждого элемента
    vector<int> connectionCount(N, 0);
    for (int i = 0; i < N; ++i) {
        int count = 0;
        for (int j = 0; j < N; ++j)
            if (matrix[i][j] == 1)
                count++;
        connectionCount[i] = count;
    }

    // вывод количества связей
    cout << "\nКоличество связей:\n";
    for (int i = 0; i < N; ++i) {
        cout << "Элемент " << i + 1 << ": " << connectionCount[i] << endl;
    }

    cout << endl;
}

int main() {
    cout << "Лабораторная №4 — Подсчёт числа связей между элементами\n";

    // несколько автоматических тестов
    runTest(5);   // маленький тест
    runTest(10);  // средний тест
    runTest(100); // крупный тест (матрица не выводится, только результаты)

    return 0;
}
