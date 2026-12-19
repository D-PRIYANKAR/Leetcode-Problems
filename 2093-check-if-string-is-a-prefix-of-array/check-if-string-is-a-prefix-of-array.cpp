class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string concatenated = "";  // String to store concatenated words
      
        // Iterate through each word in the words array
        for (const auto& word : words) {
            // Append current word to the concatenated string
            concatenated += word;
          
            // If concatenated string exceeds target string length, it can't be a match
            if (concatenated.size() > s.size()) {
                return false;
            }
          
            // If concatenated string has same length as target, check if they're equal
            if (concatenated.size() == s.size()) {
                return concatenated == s;
            }
        }
      
        // If we've used all words but haven't matched the target string, return false
        return false;
    }
};
