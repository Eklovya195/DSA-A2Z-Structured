/*
Problem: 44. Wildcard Matching
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/wildcard-matching/description/?utm=codolio"
==================================================
Given an input string (s) and a pattern (p), implement wildcard pattern matching with support for '?' and '*' where:
'?' Matches any single character.
'*' Matches any sequence of characters (including the empty sequence).
The matching should cover the entire input string (not partial).

Input: s = "cb", p = "?a"
Output: false
Explanation: '?' matches 'c', but the second letter is 'a', which does not match 'b'.
==================================================
*/


//Memoization Approach (Top-Down DP)
/*
Algorithm:
    We solve this using recursion with memoization.
    Define a function f(i, j):
    ● i → index in string s
    ● j → index in pattern p
    ● It returns whether S[0..i] matches p[0..j]
    Base cases:
        ● If i < 0 and j < 0 → both strings finished → true
        ● If j < 0 and i >= 0 → pattern finished but text left → false
        ● If i < 0 and j >= 0 → text finished, pattern must be all '*'
    Recursive cases:
        ● If s[i] == p[j] or p[j] == '?'
            → move both pointers: f(i-1, j-1)
        ● If p[j] == '*'
            ○ match empty sequence → f(i-1, j)
            ○ match one or more characters → f(i, j-1)
        ● Else → characters do not match → false
    We store results in dp[i][j] to avoid recomputation.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool f(int i,int j,string &s,string &p,vector<vector<int>> &dp){
        //base case
        if(i<0 && j<0) return true;
        if(j<0 && i>=0) return false;
        if(i<0 && j>=0){
            for(int a=0;a<=j;a++){
                if(p[a]!='*') return false;
            }
            return true;
        }

        if(dp[i][j] != -1) return dp[i][j];
        //if char match or ?/* present
        if(s[i]==p[j] || p[j]=='?'){
           return dp[i][j] = f(i-1,j-1,s,p,dp);
        }else if(p[j] == '*'){
            return dp[i][j] = f(i-1,j,s,p,dp) || f(i,j-1,s,p,dp);
        }

        return dp[i][j] = false;
    }
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(m,-1));
        return f(n-1,m-1,s,p,dp);
    }
};

int main(){
    string s1 = "aa";
    string s2 = "*";
    Solution obj;
    cout << obj.isMatch(s1,s2);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(n × m) + O(n+m)
    A 2D DP table of size (n+1) × (m+1) is used + (n+m) for recursion
==================================================
*/


//Memoization with 1 based indexing so that it will be easy to convert it into Tabulation Approach
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool f(int i,int j,string &s,string &p,vector<vector<int>> &dp){
        //base case
        if(i==0 && j==0) return true;
        if(j==0 && i>0) return false;
        if(i==0 && j>0){
            for(int a=1;a<=j;a++){
                if(p[a-1]!='*') return false;
            }
            return true;
        }

        if(dp[i][j] != -1) return dp[i][j];
        //if char match or ?/* present
        if(s[i-1]==p[j-1] || p[j-1]=='?'){
           return dp[i][j] = f(i-1,j-1,s,p,dp);
        }else if(p[j-1] == '*'){
            return dp[i][j] = f(i-1,j,s,p,dp) || f(i,j-1,s,p,dp);
        }

        return dp[i][j] = false;
    }
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        //Memoization Approach
        vector<vector<int>> dp(n+1,vector<int>(m+1,-1));
        return f(n,m,s,p,dp);
    }
};

int main(){
    string s1 = "aa";
    string s2 = "*";
    Solution obj;
    cout << obj.isMatch(s1,s2);
    return 0;
}
*/

//Tabulation Approach
/*
Algorithm:
    To remove recursion, we shift indices by 1.
    Define:
    dp[i][j] = true if s[0..i-1] matches p[0..j-1]
    Base cases:
        ● dp[0][0] = true
        ● dp[i][0] = false (empty pattern cannot match non-empty text)
        ● dp[0][j] = true only if first j characters of pattern are all '*'
    Transitions:
    ● If s[i-1] == p[j-1] or p[j-1] == '?'
        dp[i][j] = dp[i-1][j-1]
    ● If p[i-1] == '*'
        dp[i][j] = dp[i-1][j] || dp[i][j-1]
    ● Else
        dp[i][j] = false
    Final answer is dp[n][m].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        //Tabulation Approach with 1 based indexing
        vector<vector<bool>> dp(n+1,vector<bool>(m+1,false));
        //base case
        dp[0][0] = true;
        for(int j=1;j<=m;j++){
            bool flag = true;
            for(int a=1;a<=j;a++){
                if(p[a-1]!='*') {
                    flag = false;
                    break;
                }
            }
            dp[0][j] = flag;
        }

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                if(s[i-1]==p[j-1] || p[j-1]=='?'){
                    dp[i][j] = dp[i-1][j-1];
                }else if(p[j-1] == '*'){
                    dp[i][j] = dp[i-1][j] || dp[i][j-1];
                }else{
                    dp[i][j] = false;
                }
            }
        }
        return dp[n][m];
    }
};

int main(){
    string s1 = "aa";
    string s2 = "*";
    Solution obj;
    cout << obj.isMatch(s1,s2);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(n × m)
    A 2D DP table of size (n+1) × (m+1) is used
==================================================
*/


//Tabulation Approach with space optimization
/*
Algorithm:
    To remove recursion, we shift indices by 1.
    Define:
    dp[i][j] = true if s[0..i-1] matches p[0..j-1]
    From the DP relation:
    dp[i][j] depends on:
        ● dp[i-1][j-1]
        ● dp[i-1][j]
        ● dp[i][j-1]
    So we only need:
        ● previous row (prev)
        ● current row (cur)
    Base cases:
        ● prev[0] = true
        ● prev[j] = true only if first j characters of pattern are all '*'
    Transitions:
    ● If s[i-1] == p[j-1] or p[j-1] == '?'
        cur[j] = prev[j-1]
    ● If p[i-1] == '*'
        cur[j] = prev[j] || cur[j-1]
    ● Else
        cur[j] = false
    Final answer prev[m].
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        //Tabulation Approach with 1 based indexing and space optimization
        vector<bool> prev(m+1,false),cur(m+1,false);
        //base case
        prev[0] = true;
        for(int j=1;j<=m;j++){
            bool flag = true;
            for(int a=1;a<=j;a++){
                if(p[a-1]!='*') {
                    flag = false;
                    break;
                }
            }
            prev[j] = flag;
        }

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                if(s[i-1]==p[j-1] || p[j-1]=='?'){
                    cur[j] = prev[j-1];
                }else if(p[j-1] == '*'){
                    cur[j] = prev[j] || cur[j-1];
                }else{
                    cur[j] = false;
                }
            }
            prev = cur;
        }
        return prev[m];
    }
};

int main(){
    string s1 = "aa";
    string s2 = "*";
    Solution obj;
    cout << obj.isMatch(s1,s2);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(2*m)
    2 1D DP table of size (m+1) are used
==================================================
*/

