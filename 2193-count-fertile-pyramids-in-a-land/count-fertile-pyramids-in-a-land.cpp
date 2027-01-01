class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = count(grid);
        reverse(grid.begin(), grid.end());
        return total + count(grid);
    }

private:
    int count(const vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> dp = grid;
        int result = 0;
        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (dp[i][j] && grid[i + 1][j]) {
                    dp[i][j] = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                    result += dp[i][j] - 1;
                }
            }
        }
        return result;
    }
};