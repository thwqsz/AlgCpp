class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int farthest = 0; // самая дальняя позиция, куда можем попасть

        for (int i = 0; i < n; ++i) {
            if (i > farthest) return false; // если индекс недостижим — всё, застряли
            farthest = max(farthest, i + nums[i]); // обновляем максимум достижимости
            if (farthest >= n - 1) return true;    // если уже можем попасть в конец — успех
        }

        return true; // если цикл прошёл — значит добрались
    }
};
