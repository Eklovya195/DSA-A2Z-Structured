/*
Problem: 516. Longest Palindromic Subsequence
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/longest-palindromic-subsequence/description/?utm=codolio"
==================================================
Given a string s, we need to find the length of the longest palindromic subsequence present
in it.
A palindrome reads the same from left to right and right to left.
A subsequence is formed by deleting some or no characters without changing the order of the
remaining characters.

Input: s = "bbbab"
Output: 4
Explanation: One possible longest palindromic subsequence is "bbbb".
==================================================
*/

//memoization Approach without converting it into LCS problem
/*
class Solution {
public:
    //Memoization Approach without converting it into lcs
    int rec(int i,int j,string &s,vector<vector<int>> &dp){
        //base case
        if(i>j) return 0;
        if(i==j) return 1;

        if(dp[i][j]!=-1) return dp[i][j];

        if(s[i]==s[j]){
            dp[i][j] = 2 + rec(i+1,j-1,s,dp);
        }
        else{
            dp[i][j] = max(rec(i+1,j,s,dp),rec(i,j-1,s,dp));
        }

        return dp[i][j];
    }

    int longestPalindromeSubseq(string s){
        int n = s.size();
        vector<vector<int>> dp(n,vector<int>(n,-1));
        return rec(0,n-1,s,dp);
    }
};
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
Algorithm:
    We define a recursive function
    str2 = reverse(str1);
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
    //Memoization Approach using lcs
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

    int longestPalindromeSubseq(string s){
        int n = s.size();
        //just do the reverse of string and apply lcs 
        string s2 = s;
        reverse(s2.begin(),s2.end());
        vector<vector<int>> dp(n,vector<int>(n,-1));
        return rec(n-1,n-1,s,s2,dp);
    }
};

int main(){
    string s1 = "bbbab";
    Solution obj;
    int ans = obj.longestPalindromeSubseq(s1);
    cout << ans;
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × n)
    There are n*m unique (ind1, ind2) states, each solved once.
Space Complexity: O(n × n) + O(n + n)
    O(n*n) for DP table and O(n+n) for recursion stack.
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
    A palindrome remains the same when reversed.
    So, the Longest Palindromic Subsequence (LPS) of a string is the same as the Longest
    Common Subsequence (LCS) between the string and its reverse.
    Steps:
    1. Take the original string s.
    2. Create another string t which is the reverse of s.
    3. Now find the LCS length between s and t.
    4. The obtained LCS length is the length of the longest palindromic subsequence.
    DP construction:
    ● Create a DP table dp[n+1][n+1] where
    dp[i][j] = LCS length of s[0..i-1] and t[0..j-1]
    ● If characters match:
    dp[i][j] = 1 + dp[i-1][j-1]
    ● Else:
    dp[i][j] = max(dp[i-1][j], dp[i][j-1])
    Finally, return dp[n][n].
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach using lcs
    int longestPalindromeSubseq(string text1) {
        int n = text1.size();
        string text2 = text1;
        reverse(text2.begin(),text2.end());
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
    string s1 = "bbbab";
    Solution obj;
    int ans = obj.longestPalindromeSubseq(s1);
    cout << ans;
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × n)
We fill each cell of the DP table once.
Space Complexity: O(n × n)
A 2D DP table of size (n+1) × (n+1) is used.
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm
   In the tabulation approach, we observe that:
    ● To compute the current row, we only need the previous row.
    ● So instead of a full 2D DP table, we use two 1D arrays.
    Steps:
    1. Reverse the string s to get t.
    2. Use two arrays:
    ○ prev → represents dp[i-1][*]
    ○ cur → represents dp[i][*]
    3. Apply the same LCS logic as before.
    4. After each row, assign prev = cur.
    5. The final answer will be in prev[n]
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach with space optimization
    int longestPalindromeSubseq(string text1) {
        int n = text1.size();
        string text2 = text1;
        reverse(text2.begin(),text2.end());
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
    string s1 = "bbbab";
    Solution obj;
    int ans = obj.longestPalindromeSubseq(s1);
    cout << ans;
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × n)
We still process all character pairs once.
Space Complexity: O(n)
Only two arrays of size n+1 are used instead of a full 2D table.
==================================================
*/
