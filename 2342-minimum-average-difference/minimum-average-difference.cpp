class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        using ll = long long;
      
        // Initialize prefix sum and suffix sum
        ll prefixSum = 0;
        ll suffixSum = accumulate(nums.begin(), nums.end(), 0LL);
      
        // Track the index with minimum average difference
        int resultIndex = 0;
        ll minDifference = suffixSum;  // Initial difference when all elements are in right part
      
        // Iterate through each possible split position
        for (int i = 0; i < n; ++i) {
            // Update prefix and suffix sums
            prefixSum += nums[i];
            suffixSum -= nums[i];
          
            // Calculate average of left part (indices 0 to i)
            ll leftAverage = prefixSum / (i + 1);
          
            // Calculate average of right part (indices i+1 to n-1)
            // Handle edge case when right part is empty (i == n-1)
            ll rightAverage = (n - i - 1 == 0) ? 0 : suffixSum / (n - i - 1);
          
            // Calculate absolute difference between two averages
            ll currentDifference = abs(leftAverage - rightAverage);
          
            // Update minimum difference and corresponding index if current is smaller
            if (currentDifference < minDifference) {
                resultIndex = i;
                minDifference = currentDifference;
            }
        }
      
        return resultIndex;
    }
};
