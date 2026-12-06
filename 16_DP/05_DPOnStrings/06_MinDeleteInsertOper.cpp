/*
Problem: 583. Delete Operation for Two Strings
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/delete-operation-for-two-strings/description/?utm=codolio"
==================================================
We are given two strings str1 and str2.
We are allowed only two operations on str1:
1. Delete any character
2. Insert any character
Our task is to find the minimum number of operations required to convert str1 into str2.
Pre-requisite: Longest Common Subsequence

Example 1:
str1 = "kitten", str2 = "sitting"
To convert:
● delete 'k', insert 's'
● delete 'e', insert 'i'
● insert 'g'
Total operations = 5
==================================================
*/

//Memoization Approach
/*
Algorithm:
    Instead of directly minimizing operations, we first think how to maximize what we can keep
    unchanged.
    The characters that can remain unchanged in both strings (in the same order) form the Longest
    Common Subsequence (LCS)
    lcs(idx1,idx2)
    step1: Run lcs(idx1,idx2),
    step2: base case:
        if goes out of bound 
        if i<0 or j<0 return 0
    step3: if match 
        reduce both idx by one (i-1,j-1)
    step4: if char doesn't match
        take maximum of (i-1,j) and (i,j-1)
    step5:use dp to reduce number of steps on dp[idx1][idx2]
    step6: return (n+m)-(2*lcs(idx1,idx2)) as answer

*/
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Memoization Approach
    int lcs(int i,int j,string &s1,string &s2,vector<vector<int>> &dp){
        //base case
        if(i<0 || j<0) return 0;

        if(dp[i][j] != -1) return dp[i][j];
        //match
        if(s1[i]==s2[j]){
            return dp[i][j] = 1 + lcs(i-1,j-1,s1,s2,dp);
        }
        //don't match
        return dp[i][j] = max(lcs(i-1,j,s1,s2,dp),lcs(i,j-1,s1,s2,dp));
    }

    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n,vector<int>(m,-1));
        int k = lcs(n-1,m-1,word1,word2,dp);
        return (n+m)-(2*k);
    }
};

int main(){
    string s1 = "sea";
    string s2 = "eat";
    Solution obj;
    int ans = obj.minDistance(s1,s2);
    cout << ans;
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(n × m) + O(n+m)
    A 2D DP table of size (n+1) × (m+1) is used + recursion stack is used
==================================================
*/

//Tabulation Approach
/*
Algorithm:
    Instead of directly minimizing operations, we first think how to maximize what we can keep unchanged.
    The characters that can remain unchanged in both strings (in the same order) form the Longest
    Common Subsequence (LCS).
    Let:
    ● n = length of str1
    ● m = length of str2
    ● k = length of LCS of str1 and str2
    Steps:
    1. Keep the k LCS characters intact.
    2. Delete the remaining characters from str1: (n - k) deletions.
    3. Insert the remaining characters of str2: (m - k) insertions.
    So,
    Minimum operations = (n - k) + (m - k)
    To compute k, we use DP to find LCS.
    DP definition:
    ● dp[i][j] = length of LCS of str1[0..i-1] and str2[0..j-1]
    Transition:
    ● If characters match:
    dp[i][j] = 1 + dp[i-1][j-1]
    ● Else:
    dp[i][j] = max(dp[i-1][j], dp[i][j-1])
    Final LCS length = dp[n][m]   
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach
    int lcs(string &word1,string &word2){
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(word1[i-1] == word2[j-1]){
                    dp[i][j] = 1 +dp[i-1][j-1];
                }
                //match here is the changes made
                else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }
        return dp[n][m];
    }
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        int k = lcs(word1,word2);
        return (n+m)-(2*k);
    }
};

int main(){
    string s1 = "sea";
    string s2 = "eat";
    Solution obj;
    int ans = obj.minDistance(s1,s2);
    cout << ans;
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

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm:
    In the tabulation approach, to compute the current DP row, we only need:
    ● the previous row
    ● the current row itself
    So we can optimize space by using two 1D arrays:
    ● prev → represents dp[i-1][*]
    ● cur → represents dp[i][*]
    Steps:
    1. Initialize prev and cur arrays of size m+1.
    2. Compute LCS row by row using the same transition.
    3. After each row, assign prev = cur.
    4. LCS length will be in prev[m].
    5. Answer = (n - lcs) + (m - lcs).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach with space optimization
    int lcs(string &word1,string &word2){
        int n = word1.size();
        int m = word2.size();
        vector<int> prev(m+1,0),curr(m+1,0);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(word1[i-1] == word2[j-1]){
                    curr[j] = 1 + prev[j-1];
                }
                //match here is the changes made
                else curr[j] = max(prev[j],curr[j-1]);
            }
            prev = curr;
        }
        return curr[m];
    }
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        int k = lcs(word1,word2);
        return (n+m)-(2*k);
    }
};

int main(){
    string s1 = "sea";
    string s2 = "eat";
    Solution obj;
    int ans = obj.minDistance(s1,s2);
    cout << ans;
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    All character pairs are still processed once.
Space Complexity: O(m)
    Only two 1D arrays of size m+1 are used instead of a full 2D DP table.
==================================================
*/
