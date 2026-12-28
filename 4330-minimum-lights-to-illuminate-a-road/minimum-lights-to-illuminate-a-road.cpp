class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                diff[max(0, i - lights[i])]++;
                diff[min(n - 1, i + lights[i]) + 1]--;
            }
        }

        int cover = 0, dark = 0, result = 0;

        for (int i = 0; i < n; i++) {
            cover += diff[i];
            if (cover == 0) {
                dark++;
            } else {
                result += (dark + 2) / 3;
                dark = 0;
            }
        }

        return result + (dark + 2) / 3;
    }
};