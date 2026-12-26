class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bitset<101> on;
        for (int b : bulbs) {
            on.flip(b);
        }
        vector<int> result;
        for (int i = 1; i <= 100; ++i) {
            if (on[i]) {
                result.push_back(i);
            }
        }
        return result;
    }
};