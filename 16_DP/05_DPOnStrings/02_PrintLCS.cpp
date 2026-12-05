/*
Problem: 1143. Longest Common Subsequence (LCS) DP-26
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.naukri.com/code360/problems/print-longest-common-subsequence_8416383"
==================================================
Given two strings str1 and str2, we need to print the longest common subsequence
(LCS) between them.
A subsequence maintains the relative order of characters but does not need to be contiguous.
This problem is an extension of Longest Common Subsequence (DP - 25) where instead of
only finding the length, we also reconstruct and print the actual subsequence.
Example 1:
str1 = "abcd", str2 = "bdef"
The LCS is "bd".
==================================================
*/

/*
Algorithm:
    To print the LCS, we first build the DP table for LCS length, then trace back from the table to construct the subsequence.
    Steps:
    1. Let n = length of str1, m = length of str2.
    2. Create a DP table dp[n+1][m+1] where
    dp[i][j] stores the length of LCS of str1[0..i-1] and str2[0..j-1].
    3. Fill the DP table:
        ○ If str1[i-1] == str2[j-1],
            dp[i][j] = 1 + dp[i-1][j-1]
        ○ Else,
            dp[i][j] = max(dp[i-1][j], dp[i][j-1])
    4. After filling the table, start from dp[n][m] and reconstruct the LCS:
        ○ If characters match, add the character to answer last idx and move diagonally (i-1,j-1)
        ○ Else, move in the direction of the larger DP value:
            ■ If dp[i-1][j] > dp[i][j-1], move up(i--)
            ■ Otherwise, move left(j--)
    5. Continue until i == 0 or j == 0.
    6. The LCS is built
*/

#include <bits/stdc++.h>
using namespace std;

string findLCS(int n, int m,string &s1, string &s2){
		vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //match
                if(s1[i-1]==s2[j-1]){
                    dp[i][j] = 1 + dp[i-1][j-1];
                }
                //not match
                else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }

        // printing lcs start from here
        int len = dp[n][m];
        string ans = "";
        for(int i=0;i<len;i++){
            ans += '$';
        }

        int idx = len-1;
        int i=n,j=m;
        while(i>0 && j>0){
            if(s1[i-1]==s2[j-1]){
                ans[idx] = s1[i-1];
                idx--;
                i--;
                j--;
            }
            else if(dp[i-1][j]>dp[i][j-1]){
                i--;
            }else{
                j--;
            }
        }
        return ans;
}

int main(){
    string s1 = "abcab";
    string s2 = "cbab";
    int n = s1.size();
    int m = s2.size();
    string ans = findLCS(n,m,s1,s2);
    cout << ans;
    return 0;
}

/*
==================================================
Complexity Analysis
Time Complexity: O(N × M) + O(N + M)
    ● O(N × M) to build the DP table
    ● O(N + M) to reconstruct the LCS by tracing back
Space Complexity: O(N × M)
    We use a 2D DP table of size (n+1) × (m+1) to store LCS lengths
==================================================
*/