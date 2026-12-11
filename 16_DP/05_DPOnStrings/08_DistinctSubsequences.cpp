/*
Problem: 115. Distinct Subsequences
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/distinct-subsequences/description/?utm=codolio"
==================================================
Given two strings s and t, we need to count how many distinct subsequences of s are equal to t.
A subsequence is formed by deleting zero or more characters from s without changing the
order of remaining characters.
Example 1:
s = "axbxax", t = "axa"
There are 2 distinct ways to form "axa" from s.
==================================================
*/

//Memoization Approach(Take or Not Take)
//It also correct if you do it like that
/*
We use recursion with memoization.
    Define a recursive function f(i, j):
    ● i → current index in s
    ● j → current index in t
    ● It returns the number of ways to form t[j:] from s[i:]
    Base cases:
    ● If j == t.length(), we have successfully formed t, so return 1.
    ● If i == s.length() and j < t.length(), s is exhausted, so return 0.
    Recursive cases:
    ● If s[i] == t[j]:
        Take this character → f(i-1, j-1)
    ● else:
        don't take the char -> f(i-1,j)
    ● Add both of them
    To avoid recomputation, store results in a 2D DP array dp[i][j].
*/
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int i,int j,string &s,string &t,vector<vector<int>> &dp){
        //base case
        if(j<0) return 1;
        if(i<0) return 0;
        
        if(dp[i][j]!=-1) return dp[i][j];
        //take or not take
        int notPick = f(i-1,j,s,t,dp);

        //pick 
        int pick = 0;
        if(s[i]==t[j]){
            pick = f(i-1,j-1,s,t,dp);
        }

        return dp[i][j] = pick+notPick;
    }

    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n,vector<int>(m,-1));
        return f(n-1,m-1,s,t,dp);
    }
};

int main(){
    string s1 = "rabbbit";
    string s2 = "rabbit";
    Solution obj;
    cout << obj.numDistinct(s1,s2);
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

//Memoization Approach
/*
Algorithm:
    We use recursion with memoization.
    Define a recursive function f(i, j):
    ● i → current index in s
    ● j → current index in t
    ● It returns the number of ways to form t[j:] from s[i:]
    Base cases:
    ● If j == t.length(), we have successfully formed t, so return 1.
    ● If i == s.length() and j < t.length(), s is exhausted, so return 0.
    Recursive cases:
    ● If s[i] == t[j], we have two choices:
    1. Take this character → f(i-1, j-1)
    2. Skip this character → f(i-1, j)
    Add both results.
    ● If s[i] != t[j], we can only skip s[i] → f(i-1, j).
    To avoid recomputation, store results in a 2D DP array dp[i][j].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int i,int j,string &s,string &t,vector<vector<int>> &dp){
        //base case
        if(j<0) return 1;
        if(i<0) return 0;
        
        if(dp[i][j]!=-1) return dp[i][j];

        if(s[i]==t[j]){
            return dp[i][j] = f(i-1,j-1,s,t,dp) + f(i-1,j,s,t,dp);
        }

        return dp[i][j] = f(i-1,j,s,t,dp);
    }

    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n,vector<int>(m,-1));
        return f(n-1,m-1,s,t,dp);
    }
};

int main(){
    string s1 = "rabbbit";
    string s2 = "rabbit";
    Solution obj;
    cout << obj.numDistinct(s1,s2);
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


//Tabulation Approach
/*
Algorithm:
    We convert the memoized solution into bottom-up DP.
    We used 1 based indexing as used in LCS because here we need to write base case of -1 into 0
    Define:
    ● dp[i][j] = number of ways to form t[j:] from s[i:]
    Initialization:
    ● dp[i][0] = 1 for all i.
    ● dp[0][j] = 0 for j < m and j>=1.
    Transition:
    ● If s[i-1] == t[j-1]:
        pick = dp[i-1][j-1]
    ● Else:
        notPick = dp[i-1][j]
    ● dp[i][j] = (pick+notPick)%M
    Answer is dp[n][m].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9+7;
public:
    int numDistinct(string s, string t) {
        //Tabulation Approach
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        //base case
        for(int i=0;i<n;i++) dp[i][0] = 1;
        // for(int j=1;j<m;j++) dp[0][j] = 0;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //take or not take
                int notPick = dp[i-1][j];

                //pick 
                int pick = 0;
                if(s[i-1]==t[j-1]){
                    pick = dp[i-1][j-1];
                }
                dp[i][j] = (pick+notPick)%M;
            }
        }
        return dp[n][m];
    }
};

int main(){
    string s1 = "rabbbit";
    string s2 = "rabbit";
    Solution obj;
    cout << obj.numDistinct(s1,s2);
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
    We convert the memoized solution into bottom-up DP.
    We used 1 based indexing as used in LCS because here we need to write base case of -1 into 0
    Define:
    ● curr[j] = number of ways to form t[j:] from s[i:]
    Initialization:
    ● dp[i][0] = 1 for all i.
    ● dp[0][j] = 0 for j < m and j>=1.
    Transition:
    ● If s[i-1] == t[j-1]:
        pick = dp[i-1][j-1]
    ● Else:
        notPick = dp[i-1][j]
    ● dp[i][j] = (pick+notPick)%M
    Answer is dp[n][m].
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9+7;
public:
    int numDistinct(string s, string t) {
        //Tabulation Approach with space optimization
        int n = s.size();
        int m = t.size();
        vector<int> prev(m+1,0),curr(m+1,0);
        //base case
        prev[0] =  curr[0] = 1;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //take or not take
                int notPick = prev[j];

                //pick 
                int pick = 0;
                if(s[i-1]==t[j-1]){
                    pick = prev[j-1];
                }
                curr[j] = (pick+notPick)%M;
            }
            prev = curr;
        }
        return prev[m];
    }
};

int main(){
    string s1 = "rabbbit";
    string s2 = "rabbit";
    Solution obj;
    cout << obj.numDistinct(s1,s2);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(2*m)
    2 1D DP table of size (m+1) are used
==================================================
*/

//Tabulation Approach with space optimization (single 1D array)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9+7;
public:
    int numDistinct(string s, string t) {
        //Tabulation Approach with space optimization
        int n = s.size();
        int m = t.size();
        vector<int> dp(m+1,0);
        //base case
        dp[0] = 1;

        for(int i=1;i<=n;i++){
            for(int j=m;j>=1;j--){
                //take or not take
                int notPick = dp[j];

                //pick 
                int pick = 0;
                if(s[i-1]==t[j-1]){
                    pick = dp[j-1];
                }
                dp[j] = (pick+notPick)%M;
            }
        }
        return dp[m];
    }
};

int main(){
    string s1 = "rabbbit";
    string s2 = "rabbit";
    Solution obj;
    cout << obj.numDistinct(s1,s2);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(m)
    1D DP table of size (m+1) are used
==================================================
*/