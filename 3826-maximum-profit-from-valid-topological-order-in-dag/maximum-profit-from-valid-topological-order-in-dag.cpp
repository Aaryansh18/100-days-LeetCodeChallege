class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (const auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] < 0) continue;

            int pos = __builtin_popcount(mask) + 1;
            int rest = full ^ mask;

            while (rest) {
                int v = __builtin_ctz(rest);
                rest &= rest - 1;

                if ((pre[v] & mask) == pre[v]) {
                    int next = mask | (1 << v);
                    dp[next] = max(dp[next], dp[mask] + score[v] * pos);
                }
            }
        }

        return dp[full];
    }
};