
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> pref(n, -1);
        vector<int> suff(n, -1);

        // Step 1: Earliest matching positions
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j == m) break;

            pref[i] = j;
            j++;
        }

        // Already a subsequence?
        if (pref[n - 1] != -1) return true;

        // Step 2: Latest matching positions
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j < 0) break;

            suff[i] = j;
            j--;
        }

        // Step 3: Try replacing each character
        for (int i = 0; i < n; i++) {

            int left = (i == 0) ? -1 : pref[i - 1];
            int right = (i == n - 1) ? m : suff[i + 1];

            // Check whether prefix and suffix are valid
            if (i > 0 && left == -1) continue;
            if (i < n - 1 && right == -1) continue;

            // At least one position must remain
            if (left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};
