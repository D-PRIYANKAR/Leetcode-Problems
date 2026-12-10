class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> valueToIndex;
      
        for (int i = 0; i < nums.size(); ++i) {
            valueToIndex[nums[i]] = i;
        }
        for (auto& operation : operations) {
            int oldValue = operation[0];
            int newValue = operation[1];
          
            int index = valueToIndex[oldValue];
          
            nums[index] = newValue;
          
            valueToIndex[newValue] = index;
        }
        return nums;
    }
};
