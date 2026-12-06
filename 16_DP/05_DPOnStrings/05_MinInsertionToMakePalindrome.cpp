/*
Problem: 1312. Minimum Insertion Steps to Make a String Palindrome
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/?utm=codolio"
==================================================
Given a string s, we need to find the minimum number of insertions required to make the
string a palindrome.
A palindrome reads the same forward and backward.
We are allowed to insert characters at any position in the string.

Example 1:
s = "abcaa"
We can insert "c" and "b" to form "abcacba", which is a palindrome.
So the answer is 2.
==================================================
*/


//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
Algorithm:
    To make a string a palindrome with minimum insertions, we use the concept of Longest
    Palindromic Subsequence (LPS).
    Key idea:
    ● If we keep the longest palindromic subsequence intact, the remaining characters must be inserted to make the string a palindrome.
    ● Therefore:
    Minimum insertions = length of string − length of LPS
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
    finally return answer as n-func(ind1,ind2)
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

    int minInsertions(string s){
        int n = s.size();
        //just do the reverse of string and apply lcs 
        string s2 = s;
        reverse(s2.begin(),s2.end());
        vector<vector<int>> dp(n,vector<int>(n,-1));
        //just reduce lcs from total length of string to get min insertion
        return n-rec(n-1,n-1,s,s2,dp);
    }
};

int main(){
    string s1 = "leetcode";
    Solution obj;
    int ans = obj.minInsertions(s1);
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
    To make a string a palindrome with minimum insertions, we use the concept of Longest
    Palindromic Subsequence (LPS).
    Key idea:
    ● If we keep the longest palindromic subsequence intact, the remaining characters must be inserted to make the string a palindrome.
    ● Therefore:
    Minimum insertions = length of string − length of LPS
    How to find LPS:
    ● The Longest Palindromic Subsequence of a string is equal to the Longest Common
    Subsequence (LCS) between the string and its reverse.
    Steps:
    1. Take the string s.
    2. Reverse it to get rev.
    3. Find LCS of s and rev using DP.
    4. Let k be the length of LPS.
    5. Answer = n - k, where n is the length of s.
        Example dry run for "abcaa":
        ● Reverse = "aacba"
        ● LPS length = 3 ("aaa")
        ● Minimum insertions = 5 − 3 = 2
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach using lcs
    //longest palindrome subsequence using lcs
    int longestPalindromeSubsequence(string &s1,string &s2){
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        //base case no need to write as all cells are alrady 0 in dp
        // for(int i=0;i<=n;i++) dp[i][0] = 0;
        // for(int j=0;j<=m;j++) dp[0][j] = 0;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(s1[i-1] == s2[j-1]){
                    dp[i][j] = 1 + dp[i-1][j-1];
                }
                //match
                else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }
        return dp[n][m];
    }

    int lcs(string &s){
        string s1 = s;
        reverse(s1.begin(),s1.end());
        return longestPalindromeSubsequence(s,s1);
    }
    int minInsertions(string s) {
        int n = s.size();
        int k = lcs(s);
        return n-k;
    }
};

int main(){
    string s1 = "leetcode";
    Solution obj;
    int ans = obj.minInsertions(s1);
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
   In the tabulation approach, we only use:
    ● the previous DP row
    ● the current DP row
    So instead of a full 2D DP array, we use two 1D arrays.
    Steps:
    1. Reverse the string to get rev.
    2. Use two arrays prev and cur of size N+1.
    3. Compute LCS row by row.
    4. After each row, assign prev = cur.
    5. LPS length = final LCS value.
    6. Minimum insertions = n - LPS.
    This approach reduces space while keeping the same logic.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach using lcs with space optimization
    //longest palindrome subsequence using lcs
    int longestPalindromeSubsequence(string &s1,string &s2){
        int n = s1.size();
        int m = s2.size();
        vector<int> prev(m+1,0),curr(m+1,0);
        //base case no need to write as all cells are alrady 0 in dp
        // for(int i=0;i<=n;i++) dp[i][0] = 0;
        // for(int j=0;j<=m;j++) dp[0][j] = 0;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(s1[i-1] == s2[j-1]){
                    curr[j] = 1 + prev[j-1];
                }
                //match
                else curr[j] = max(prev[j],curr[j-1]);
            }
            prev = curr;
        }
        return curr[m];
    }

    int lcs(string &s){
        string s1 = s;
        reverse(s1.begin(),s1.end());
        return longestPalindromeSubsequence(s,s1);
    }
    int minInsertions(string s) {
        int n = s.size();
        int k = lcs(s);
        return n-k;
    }
};

int main(){
    string s1 = "leetcode";
    Solution obj;
    int ans = obj.minInsertions(s1);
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
