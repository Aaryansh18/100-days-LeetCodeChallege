class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;
        for (int x : nums) {
            long long value = abs(x);
            if (value > first) {
                second = first;
                first = value;
            } else if (value > second) {
                second = value;
            }
        }
        return first * second * 100000LL;
    }
};