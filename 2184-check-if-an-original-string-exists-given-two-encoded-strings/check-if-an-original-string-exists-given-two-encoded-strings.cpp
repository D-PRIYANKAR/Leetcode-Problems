class Solution {
public:
    /**
     * Determines if two strings with wildcard numbers can possibly be equal
     * Numbers in strings represent that many lowercase letters
     * @param s1 - First string containing letters and numbers
     * @param s2 - Second string containing letters and numbers
     * @returns true if the strings can possibly be equal, false otherwise
     */
    bool possiblyEquals(std::string s1, std::string s2) {
        int s1Length = s1.length();
        int s2Length = s2.length();
      
        // dp[i][j] stores set of possible delta values at position (i, j)
        // delta represents the difference in wildcard counts between s1 and s2
        // positive delta means s1 has more wildcards to consume
        // negative delta means s2 has more wildcards to consume
        std::vector<std::vector<std::unordered_set<int>>> dp(
            s1Length + 1, 
            std::vector<std::unordered_set<int>>(s2Length + 1)
        );
      
        // Initialize: at position (0, 0) with no wildcard difference
        dp[0][0].insert(0);
      
        // Process all positions in both strings
        for (int i = 0; i <= s1Length; i++) {
            for (int j = 0; j <= s2Length; j++) {
                // Process each possible delta value at current position
                for (int delta : dp[i][j]) {
                  
                    // Case 1: Parse consecutive digits in s1 as a wildcard number
                    if (delta <= 0) {
                        int wildcardValue = 0;
                        // Parse up to 3 consecutive digits (max wildcard is 999)
                        for (int nextPos = i; nextPos < std::min(i + 3, s1Length); nextPos++) {
                            if (isDigit(s1[nextPos])) {
                                wildcardValue = wildcardValue * 10 + (s1[nextPos] - '0');
                                // Add this wildcard value to delta
                                dp[nextPos + 1][j].insert(delta + wildcardValue);
                            } else {
                                break; // Stop if we encounter a non-digit
                            }
                        }
                    }
                  
                    // Case 2: Parse consecutive digits in s2 as a wildcard number
                    if (delta >= 0) {
                        int wildcardValue = 0;
                        // Parse up to 3 consecutive digits (max wildcard is 999)
                        for (int nextPos = j; nextPos < std::min(j + 3, s2Length); nextPos++) {
                            if (isDigit(s2[nextPos])) {
                                wildcardValue = wildcardValue * 10 + (s2[nextPos] - '0');
                                // Subtract this wildcard value from delta
                                dp[i][nextPos + 1].insert(delta - wildcardValue);
                            } else {
                                break; // Stop if we encounter a non-digit
                            }
                        }
                    }
                  
                    // Case 3: Match a letter in s1 with pending wildcards from s2
                    if (i < s1Length && delta < 0 && !isDigit(s1[i])) {
                        // Consume one wildcard from s2 to match letter in s1
                        dp[i + 1][j].insert(delta + 1);
                    }
                  
                    // Case 4: Match a letter in s2 with pending wildcards from s1
                    if (j < s2Length && delta > 0 && !isDigit(s2[j])) {
                        // Consume one wildcard from s1 to match letter in s2
                        dp[i][j + 1].insert(delta - 1);
                    }
                  
                    // Case 5: Match two identical letters when no wildcards are pending
                    if (i < s1Length && j < s2Length && delta == 0 && s1[i] == s2[j]) {
                        // Both letters match, move to next position with delta = 0
                        dp[i + 1][j + 1].insert(0);
                    }
                }
            }
        }
      
        // Check if we can reach the end of both strings with balanced wildcards
        return dp[s1Length][s2Length].count(0) > 0;
    }
  
private:
    /**
     * Checks if a character is a single digit (0-9)
     * @param c - Character to check
     * @returns true if the character is a digit, false otherwise
     */
    bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }
};
