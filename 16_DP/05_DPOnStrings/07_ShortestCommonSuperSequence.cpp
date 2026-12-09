/*
Problem: 1092. Shortest Common Supersequence 
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/shortest-common-supersequence/description/?utm=codolio"
==================================================
We are given two strings S1 and S2.
We need to return their shortest common supersequence.
A supersequence is a string that contains both S1 and S2 as subsequences, meaning both
strings should appear in the same relative order, but not necessarily contiguously.

Example 1:
str1 = "mno", str2 = "nop"
The shortest common supersequence is "mnop".
==================================================
*/

//Tabulation Approach
/*
Algorithm:
    Pre-requisite: Longest Common Subsequence, Print Longest Common Subsequence
    If we simply concatenate both strings, we will always get a supersequence, but it may not be the shortest.
    To minimize the length, we should avoid repeating common characters that appear in the same order in both strings.
    These common characters are exactly the characters of the Longest Common Subsequence (LCS).
    Key ideas:
    ● Characters of the LCS should appear only once in the final string.
    ● All non-LCS characters from both strings should be placed around the LCS while maintaining order.
    ● Length of Shortest Common Supersequence = n + m - k
        where n = len(S1), m = len(S2), k = length of LCS.
    Steps to build the string:
    1. Build the DP table for LCS of S1 and S2.
    2. Start from dp[n][m] and move backwards.
    3. If S1[i-1] == S2[j-1], this character is part of LCS:
        ○ Add it once to the answer.
        ○ Move diagonally (i--, j--).
    4. If characters do not match:
        ○ Move towards the larger of dp[i-1][j] or dp[i][j-1].
        ○ Add the corresponding character to the answer.
    5. After one string is exhausted, add remaining characters of the other string.
    6. Reverse the built string to get the final answer  
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach
    string shortestCommonSupersequence(string str1, string str2){
        int n = str1.size();
        int m = str2.size();
        
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(str1[i-1] == str2[j-1]){
                    dp[i][j] = 1 +dp[i-1][j-1];
                }
                //match here is the changes made
                else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }

        //shortest common supersubsequence
        string ans = "";
        int i = n;
        int j = m;
        while(i>0 && j>0){
            if(str1[i-1]==str2[j-1]){
                ans += str1[i-1];
                i--;
                j--;
            }else if(dp[i-1][j]>dp[i][j-1]){
                ans += str1[i-1];
                i--;
            }else{
                ans += str2[j-1];
                j--;
            }
        }

        //Add remaining characters
        while(i>0){
            ans += str1[i-1];
            i--;
        }
        while(j>0){
            ans += str2[j-1];
            j--;
        }

        reverse(ans.begin(),ans.end());
        return ans;
    }
};

int main(){
    string s1 = "abac";
    string s2 = "cab";
    Solution obj;
    string ans = obj.shortestCommonSupersequence(s1,s2);
    cout << ans;
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(n × m)
    A 2D DP table of size (n+1) × (m+1) is used
==================================================
*/
