class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string t;
        for (const string& w : words) {
            t += w;
            if (t.size() == s.size()) return t == s;
            if (t.size() > s.size()) return false;
        }
        return false;
    }
};