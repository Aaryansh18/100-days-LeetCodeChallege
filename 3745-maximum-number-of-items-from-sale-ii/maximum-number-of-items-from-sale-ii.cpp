#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        
        vector<int> factorCount(n + 1, 0);
        for (auto& it : items) factorCount[it[0]]++;
        
        // Precompute freeCount per factor using harmonic sum
        vector<long long> freeCountByFactor(n + 1, 0);
        for (int f = 1; f <= n; f++) {
            if (factorCount[f] == 0) continue;
            long long cnt = 0;
            for (int mul = f; mul <= n; mul += f) cnt += factorCount[mul];
            freeCountByFactor[f] = cnt - 1;
        }
        
        int minPrice = INT_MAX;
        for (auto& it : items) minPrice = min(minPrice, it[1]);
        
        vector<pair<int,long long>> seg2;
        for (int i = 0; i < n; i++) {
            int f = items[i][0];
            long long fc = freeCountByFactor[f];
            if (fc > 0)
                seg2.push_back({items[i][1], fc});
        }
        
        sort(seg2.begin(), seg2.end());
        
        long long total = 0, rem = budget;
        
        for (auto& [p, q] : seg2) {
            if (rem <= 0) break;
            if (2LL * minPrice < p) break;
            long long buy = min(q, rem / p);
            total += buy * 2;
            rem -= buy * p;
        }
        
        total += rem / minPrice;
        return total;
    }
};