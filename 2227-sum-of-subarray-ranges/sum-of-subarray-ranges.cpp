class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumOf(nums, true) - sumOf(nums, false);
    }

private:
    long long sumOf(const vector<int>& nums, bool isMax) {
        int n = nums.size();
        long long total = 0;
        vector<int> st;
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || (isMax ? nums[st.back()] < nums[i] : nums[st.back()] > nums[i]))) {
                int mid = st.back();
                st.pop_back();
                long long left = mid - (st.empty() ? -1 : st.back());
                long long right = i - mid;
                total += (long long)nums[mid] * left * right;
            }
            st.push_back(i);
        }
        return total;
    }
};