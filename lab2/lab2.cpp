#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <string>

using namespace std;


// Возвращает вектор уникальных чисел в порядке их появления
vector<unsigned long long> deletodinakovse(const string& filepath) {
    ifstream file(filepath);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл" << filepath << endl;
        return {};
    }

    // Условия ограничения
    const unsigned long long MAX_VALUE = 18000000000000000000ULL; 
    const size_t MAX_UNIQUE = 10000; 

    // чтобы быстро проверять — встречалось ли число
    unordered_set<unsigned long long> seen; 
    // сюда записываем уникальные числа по порядку
    vector<unsigned long long> result;      

    unsigned long long value;

    while (file >> value) {
        if (value == 0 || value >= MAX_VALUE)
            continue;

        // Если число встречается впервые — добавляем в результат
        if (seen.count(value) == 0) {
            seen.insert(value);
            result.push_back(value);
        }
        if (seen.size() > MAX_UNIQUE) {
            break;
        }
    }
    if (file.bad()) {
        cerr << "Ошибка чтения файла." << endl;
    }
    file.close();
    return result;
}

void run_tests() {
    // Базовый тест — повторяющиеся значения
    {
        vector<unsigned long long> result = deletodinakovse("test1.txt");
        cout << "Тест 1 — базовый: ";
        for (auto x : result) cout << x << " ";
        cout << endl;
    }

    // Пустой файл
    {
        vector<unsigned long long> result = deletodinakovse("test2.txt");
        cout << "Тест 2 — пустой файл: ";
        for (auto x : result) cout << x << " ";
        cout << endl;
    }

    //  Все значения одинаковые
    {
        vector<unsigned long long> result = deletodinakovse("test3.txt");
        cout << "Тест 3 — все одинаковые: ";
        for (auto x : result) cout << x << " ";
        cout << endl;
    }

    // 4 Значения вне диапазона
    {
        vector<unsigned long long> result = deletodinakovse("test4.txt");
        cout << "Тест 4 — некорректные значения: ";
        for (auto x : result) cout << x << " ";
        cout << endl;
    }

    cout << "Тесты завершены";
}

int main() {
    // Основной пример
    string filename = "data.txt"; // файл с числами
    vector<unsigned long long> unique_nums = deletodinakovse(filename);

    cout << "\nУникальные значения из файла:\n";
    for (unsigned long long num : unique_nums) {
        cout << num << " ";
    }
    cout << "\n";
    run_tests();

    return 0;
}

/*
Подсчёт примерного использования памяти:
N — количество уникальных чисел
Вектор 8 * N байт 
unordered_set примерно 16 * N байт
Прочие переменные около 100 байт
*/