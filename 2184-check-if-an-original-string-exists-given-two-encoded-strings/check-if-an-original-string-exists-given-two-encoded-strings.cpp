#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        vector<vector<unordered_set<int>>> dp(n + 1, vector<unordered_set<int>>(m + 1));
        dp[0][0].insert(0);

        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                for (int diff : dp[i][j]) {
                    int num = 0;
                    for (int p = i; p < min(i + 3, n) && isdigit(s1[p]); p++) {
                        num = num * 10 + (s1[p] - '0');
                        dp[p + 1][j].insert(diff + num);
                    }

                    num = 0;
                    for (int q = j; q < min(j + 3, m) && isdigit(s2[q]); q++) {
                        num = num * 10 + (s2[q] - '0');
                        dp[i][q + 1].insert(diff - num);
                    }

                    if (i < n && diff < 0 && !isdigit(s1[i])) {
                        dp[i + 1][j].insert(diff + 1);
                    }

                    if (j < m && diff > 0 && !isdigit(s2[j])) {
                        dp[i][j + 1].insert(diff - 1);
                    }

                    if (i < n && j < m && diff == 0 && !isdigit(s1[i]) && s1[i] == s2[j]) {
                        dp[i + 1][j + 1].insert(0);
                    }
                }
            }
        }

        return dp[n][m].count(0) > 0;
    }
};