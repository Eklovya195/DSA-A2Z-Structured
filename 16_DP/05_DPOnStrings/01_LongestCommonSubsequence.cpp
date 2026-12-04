/*
Problem: 1143. Longest Common Subsequence (LCS)
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/longest-common-subsequence/?utm=codolio"
==================================================
Given two strings str1 and str2, we need to find the length of the longest common
subsequence present in both strings.
A subsequence keeps the relative order of characters but does not need to be contiguous.

Example 1:
str1 = "bdefg", str2 = "bfg"
The longest common subsequence is "bfg", so the answer is 3.
==================================================
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
Algorithm:
    We define a recursive function
    func(ind1, ind2) → length of LCS considering str1[0..ind1] and str2[0..ind2].
    Base cases:
    ● If ind1 < 0 or ind2 < 0, no characters are left, so return 0.
    Recursive cases:
    ● If str1[ind1] == str2[ind2], this character is part of LCS, so 1 + func(ind1-1, ind2-1)
    ● Otherwise, we try both possibilities and take maximum:
        ○ func(ind1, ind2-1)
        ○ func(ind1-1, ind2)
    Since the same (ind1, ind2) states repeat, we store results in a DP table
    dp[ind1][ind2]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Memoization Approach
    int rec(int i,int j,string &s1,string &s2,vector<vector<int>> &dp){
        //base case
        if(i<0 || j<0){
            return 0;
        }
        if(dp[i][j] != -1) return dp[i][j];

        //not match
        if(s1[i] == s2[j]){
            return dp[i][j] = 1 + rec(i-1,j-1,s1,s2,dp);
        }
        //match
        return dp[i][j] = max(rec(i-1,j,s1,s2,dp),rec(i,j-1,s1,s2,dp));
    }

    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size();
        int m = text2.size();
        vector<vector<int>> dp(n,vector<int>(m,-1));
        return rec(n-1,m-1,text1,text2,dp);
    }
};

int main(){
    string s1 = "abcde";
    string s2 = "ace";
    Solution obj;
    int ans = obj.longestCommonSubsequence(s1,s2);
    cout << ans;
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    There are n*m unique (ind1, ind2) states, each solved once.
Space Complexity: O(n × m) + O(n + m)
    O(n*m) for DP table and O(n+m) for recursion stack.
==================================================
*/

//Memoization -> Tabulation Steps:
    // 1.copy Base cases
    // 2. Compress all states in for loop
    // 3.copy the recurrence and return 
//Thumb Rule: whatever you have written for memoization, its opposite for tabulation
//Tabulation Approach
/*
Algorithm:
    We convert the recursive solution into a bottom-up DP approach.
    We create a DP table dp[n+1][m+1] where
    dp[i][j] = LCS length of str1[0..i-1] and str2[0..j-1].
    ->Index shifting is done to handle base cases cleanly.
    Base initialization:
        ● dp[i][0] = 0 for all i
        ● dp[0][j] = 0 for all j
    Transition:
    ● If characters match:
        dp[i][j] = 1 + dp[i-1][j-1]
    ● Else:
        dp[i][j] = max(dp[i-1][j], dp[i][j-1])
    Final answer is dp[n][m]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size();
        int m = text2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        //base case no need to write as all cells are alrady 0 in dp
        // for(int i=0;i<=n;i++) dp[i][0] = 0;
        // for(int j=0;j<=m;j++) dp[0][j] = 0;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(text1[i-1] == text2[j-1]){
                    dp[i][j] = 1 +dp[i-1][j-1];
                }
                //match
                else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }
        return dp[n][m];
    }
};

int main(){
    string s1 = "abcde";
    string s2 = "ace";
    Solution obj;
    int ans = obj.longestCommonSubsequence(s1,s2);
    cout << ans;
    return 0;
}
*/


/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
We fill each cell of the DP table once.
Space Complexity: O(n × m)
A 2D DP table of size (n+1) × (m+1) is used.
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm
   From the tabulation relation, each row depends only on:
    ● The previous row
    ● The current row (left value)
    So we only keep two 1D arrays:
    ● prev → previous row
    ● cur → current row
    Steps:
    ● Initialize both arrays with 0.
    ● For each character of str1, compute cur using prev.
    ● After each row, assign prev = cur.
    Final answer is stored in prev[m].
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach with space optimization
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size();
        int m = text2.size();
        vector<int> prev(m+1,0),curr(m+1,0);
        //base case no need to write as all cells are alrady 0 in dp
        // for(int i=0;i<=n;i++) dp[i][0] = 0;
        // for(int j=0;j<=m;j++) dp[0][j] = 0;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(text1[i-1] == text2[j-1]){
                    curr[j] = 1 + prev[j-1];
                }
                //match
                else curr[j] = max(prev[j],curr[j-1]);
            }
            prev = curr;
        }
        return prev[m];
    }
};

int main(){
    string s1 = "abcde";
    string s2 = "ace";
    Solution obj;
    int ans = obj.longestCommonSubsequence(s1,s2);
    cout << ans;
    return 0;
}


/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
We still process all character pairs once.
Space Complexity: O(m)
Only two arrays of size m+1 are used instead of a full 2D table.
==================================================
*/
