#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> degree;

        for (auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int start = pairs[0][0];
        for (auto& [node, d] : degree) {
            if (d == 1) {
                start = node;
                break;
            }
        }

        vector<int> stack = {start};
        vector<int> path;

        while (!stack.empty()) {
            int node = stack.back();
            auto& edges = graph[node];
            if (!edges.empty()) {
                stack.push_back(edges.back());
                edges.pop_back();
            } else {
                path.push_back(node);
                stack.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        result.reserve(path.size() - 1);
        for (size_t i = 0; i + 1 < path.size(); i++) {
            result.push_back({path[i], path[i + 1]});
        }
        return result;
    }
};