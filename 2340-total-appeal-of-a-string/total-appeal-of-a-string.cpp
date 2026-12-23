class Solution {
public:
    long long appealSum(string s) {
        long long totalAppealSum = 0;  // Sum of appeal values for all substrings
        long long currentContribution = 0;  // Contribution of substrings ending at current position
      
        // Track the last occurrence position of each character ('a' to 'z')
        // Initialize to -1 to indicate character hasn't appeared yet
        vector<int> lastPosition(26, -1);
      
        // Process each character in the string
        for (int i = 0; i < s.size(); ++i) {
            // Convert character to index (0-25 for 'a'-'z')
            int charIndex = s[i] - 'a';
          
            // Calculate new substrings containing current character
            // All substrings from (lastPosition[charIndex] + 1) to i will have this character
            // This adds (i - lastPosition[charIndex]) new unique character contributions
            currentContribution += i - lastPosition[charIndex];
          
            // Add current contribution to total sum
            // currentContribution represents appeal sum of all substrings ending at position i
            totalAppealSum += currentContribution;
          
            // Update last occurrence position of current character
            lastPosition[charIndex] = i;
        }
      
        return totalAppealSum;
    }
};
