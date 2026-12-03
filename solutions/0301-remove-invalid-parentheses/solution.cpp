class Solution {
private:
    bool isValid(const string& str) {
        int balance = 0;
        for (char c : str) {
            if (c == '(') {
                balance++;
            } else if (c == ')') {
                if (--balance < 0) return false;
            }
        }
        return balance == 0;
    }

    void backtrack(string& s, int start, int remOpen, int remClose, vector<string>& result) {
        if (remOpen == 0 && remClose == 0) {
            if (isValid(s)) {
                result.push_back(s);
            }
            return;
        }

        for (int i = start; i < static_cast<int>(s.size()); i++) {
            // Skip consecutive identical parentheses to avoid duplicate results
            if (i > start && s[i] == s[i - 1]) continue;

            if (s[i] == '(' && remOpen > 0) {
                string next = s.substr(0, i) + s.substr(i + 1);
                backtrack(next, i, remOpen - 1, remClose, result);
            } else if (s[i] == ')' && remClose > 0) {
                string next = s.substr(0, i) + s.substr(i + 1);
                backtrack(next, i, remOpen, remClose - 1, result);
            }
        }
    }

public:
    vector<string> removeInvalidParentheses(string s) {
        int remOpen = 0, remClose = 0;
        for (char c : s) {
            if (c == '(') {
                remOpen++;
            } else if (c == ')') {
                if (remOpen > 0) {
                    remOpen--;
                } else {
                    remClose++;
                }
            }
        }

        vector<string> result;
        backtrack(s, 0, remOpen, remClose, result);
        return result;
    }
};
