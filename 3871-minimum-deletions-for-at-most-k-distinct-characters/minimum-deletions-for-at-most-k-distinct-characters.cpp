class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> charFrequency(26, 0);
        for (char c : s) {
            charFrequency[c - 'a']++;
        }
        sort(charFrequency.begin(), charFrequency.end());
        int minDeletions = 0;
        for (int i = 0; i + k < 26; i++) {
            minDeletions += charFrequency[i];
        }
        return minDeletions;
    }
};
