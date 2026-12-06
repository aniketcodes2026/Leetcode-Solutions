class Solution {
public:
    string resultingString(string s) {
        for (int i = 0; i + 1 < s.size(); ++i) {
            if (abs(s[i+1] - s[i]) == 1 ||
                (s[i] == 'a' && s[i+1] == 'z') ||
                (s[i] == 'z' && s[i+1] == 'a')) {

                s.erase(i, 2);
                if (i > 0) i -= 2;
                else i = -1;
            }
        }
        return s;
    }
};