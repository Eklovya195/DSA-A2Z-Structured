/*
Problem: 139. Word Break
Platform: Recursion / Striver A2Z
Difficulty: Medium
Problem Link: "https://leetcode.com/problems/word-break/description/?utm=codolio"
==================================================
Problem Explanation
You are given:
● A string s
● A dictionary wordDict containing valid words
Your task is to check whether the string s can be broken into a sequence of dictionary words
Important points
● You can reuse dictionary words multiple times
● The order must follow the original string
● Every part of the string must belong to the dictionary
● If even one segment is invalid → return false


Input: s = "leetcode", wordDict = ["leet","code"]
Output: true
Explanation: Return true because "leetcode" can be segmented as "leet code".
==================================================
*/


//My DP Approach (brute Approach)
/*
Algorithm:
    1. Base Case:
        • If idx == N (we have reached the end of the string):
            • Return true if start == N (meaning the last word closed cleanly at the end of s).
            • Otherwise, return false (there are leftover unmatched characters).
    2. Memoization Check:
        • If dp[start][idx] != -1, return the stored result dp[start][idx].
    3. Form Current Substring:
        • Extract currentWord = s.substr(start, idx - start + 1)
    4. Choice 1 — Pick (End the word here):
        • Set pick = false.
        • If currentWord exists in dict:
            • Recursively solve for the remaining string starting fresh at the next index: pick = solve(idx + 1, idx + 1).
    5. Choice 2 — Not Pick (Extend the current word):
        • Keep start the same and move idx forward: notPick = solve(start, idx + 1).
    6. Store & Return:
        • Save dp[start][idx] = pick || notPick and return it.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool check(int start,int idx,string& s, unordered_set<string>& dict,vector<vector<int>>& dp){
        int n = s.size();
        //base case
        if(idx == n ){
            return start == n;
        }

        if(dp[start][idx]!=-1) return dp[start][idx];
        //this s.substr also taking O(n) time
        string currword = s.substr(start,idx-start+1);
        bool pick = false;
        if(dict.count(currword)){
            pick = check(idx+1,idx+1,s,dict,dp);
        }
        bool notPick = check(start,idx+1,s,dict,dp);
        return dp[start][idx] = pick || notPick;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();
        //store dictionary word in set for O(1) lookup
        unordered_set<string> dict(wordDict.begin(),wordDict.end());
        //Memoization 
        vector<vector<int>> dp(n,vector<int>(n,-1));
        return check(0,0,s,dict,dp);
    }
};

int main(){
    string s = "leetcode";
    vector<string> wordDict = {"leet","code"};
    Solution obj;
    cout << obj.wordBreak(s,wordDict);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
• Time Complexity: O(N³)
    There are O(N²) states (start, idx), and creating s.substr takes up to O(N) time per state.
• Space Complexity: O(n^2 + M.L)
    O(N²) for the dp table and O(M.L) for the hash set (where M is dictionary size and L is average word length)
==================================================
*/


//Optimal solution(using 1D DP and maxlen concept)
/*
Algorithm:
    1. Preprocessing (wordBreak)
        1. Let N be the length of string s.
        2. Insert all words from wordDict into an unordered_set<string> named dict for O(1) average lookup time.
        3. Iterate through wordDict to find maxlen, the length of the longest word in the dictionary.
        4. Initialize a 1D memoization array dp of size N with -1 (-1 = uncomputed, 0 = false, 1 = true).
        5. Call the recursive helper check(start = 0, ...)
    2. Recursive Helper (check(start, ...))
        State definition: Returns true if the suffix s[start ... N-1] can be segmented into valid dictionary words.
        1. Base Case:
            • If start == N, we have cleanly segmented the entire string; return true.
        2. Memoization Check:
            • If dp[start] != -1, return the cached value dp[start].
        3. Set Search Bound:
            • Calculate limit = min(N, start + maxlen) so we never check substrings longer than the longest word in dict
        4. Explore Valid Splits:
            • Loop end from start + 1 up to limit:
                • Extract the prefix s.substr(start, end - start).
                • If this prefix exists in dict AND the recursive call check(end, ...) returns true:
                    • Store dp[start] = 1 (true) and immediately return true.
        5. Store & Return Failure:
            • If no valid split works from start, store dp[start] = 0 (false) and return false
*/


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool check(int start,string& s, unordered_set<string>& dict,int maxlen,vector<int>& dp){
        int n = s.size();
        //base case
        if(start == n ){
            return true;
        }

        if(dp[start] != -1) return dp[start];
        //limit is maximum len string present in the wordDict or dict set
        int limit = min(n,start+maxlen);
        //check upto limit only 
        for(int end = start+1;end<=limit;end++){
            if(dict.count(s.substr(start,end-start)) && check(end,s,dict,maxlen,dp)){
                return dp[start] = true;
            }
        }
        return dp[start] = false;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();
        unordered_set<string> dict(wordDict.begin(),wordDict.end());
        //finding maxlength string in wordDict
        int maxlen = 0;
        for(const string& word:wordDict){
            maxlen = max(maxlen,(int)word.size());
        }
        //Memoization 
        vector<int> dp(n,-1);
        return check(0,s,dict,maxlen,dp);
    }
};

int main(){
    string s = "leetcode";
    vector<string> wordDict = {"leet","code"};
    Solution obj;
    cout << obj.wordBreak(s,wordDict);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N.L^2 + M.L)
Space Complexity: O(N + M.L)
    • N: The length of the input string s (s.size()).
    • M: The total number of words in wordDict (wordDict.size()).
    • L: The maximum length of a word in wordDict (maxlen).
==================================================
*/
