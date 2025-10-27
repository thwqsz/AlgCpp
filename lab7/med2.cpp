class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0;   // общий баланс топлива по всему маршруту
        int tank = 0;    // текущий уровень бака
        int start = 0;   // возможная стартовая позиция

        for (int i = 0; i < gas.size(); ++i) {
            int diff = gas[i] - cost[i]; // сколько остаётся после участка
            total += diff;
            tank += diff;

            // если не хватает топлива — начинаем заново со следующей станции
            if (tank < 0) {
                start = i + 1;
                tank = 0;
            }
        }

        // если общее топливо по кругу отрицательное — круг не замкнём
        return (total >= 0) ? start : -1;
    }
};

/*
Подсчёт сложности:
  - Время: O(N) — один линейный проход по всем заправкам
  - Память: O(1) — используется 5 переменных типа int (~20 байт)
*/