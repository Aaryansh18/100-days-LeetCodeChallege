#include <bits/stdc++.h>
using namespace std;

class Solution {
    // Kahn's algorithm. Returns empty vector if a cycle exists.
    vector<int> topoSort(const vector<vector<int>>& graph, vector<int>& indeg) {
        int cnt = graph.size();
        queue<int> q;
        for (int i = 0; i < cnt; i++)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        order.reserve(cnt);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : graph[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == cnt ? order : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Assign unique groups to ungrouped items
        int groupCnt = m;
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = groupCnt++;

        vector<vector<int>> itemGraph(n), groupGraph(groupCnt);
        vector<int> itemIndeg(n, 0), groupIndeg(groupCnt, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemGraph[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    groupGraph[group[b]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemIndeg);
        vector<int> groupOrder = topoSort(groupGraph, groupIndeg);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // Bucket items by group, preserving item topological order
        vector<vector<int>> bucket(groupCnt);
        for (int item : itemOrder)
            bucket[group[item]].push_back(item);

        // Concatenate buckets in group topological order
        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder)
            for (int item : bucket[g])
                result.push_back(item);

        return result;
    }
};