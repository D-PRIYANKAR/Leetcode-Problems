class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        i = res = 0
        for c in t:
            res = max(res + (s[res] == c), i + 1)
            if res == len(s): return True
            i += s[i] == c
        return False