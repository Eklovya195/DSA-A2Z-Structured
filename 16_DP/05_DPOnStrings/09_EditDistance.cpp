/*
Problem: 72. Edit Distance
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/edit-distance/description/?utm=codolio"
==================================================
We are given two strings S1 and S2.
We need to convert S1 into S2 using the minimum number of operations.
Allowed operations:
1. Delete a character
2. Insert a character
3. Replace a character
We must return the minimum operations required.

Example 1:
Input: word1 = "horse", word2 = "ros"
Output: 3
Explanation: 
horse -> rorse (replace 'h' with 'r')
rorse -> rose (remove 'r')
rose -> ros (remove 'e')
==================================================
*/


//Memoization Approach
/*
Algorithm:
    We solve the problem using recursion with memoization.
    Define a function f(i, j):
    ● i → index in S1
    ● j → index in S2
    ● It returns minimum operations to convert S1[0..i] to S2[0..j]
    Base cases:
    ● If i < 0, all remaining characters of S2 must be inserted → return j + 1
    ● If j < 0, all remaining characters of S1 must be deleted → return i + 1
    Recursive cases:
    ● If S1[i] == S2[j], no operation needed
        f(i, j) = f(i-1, j-1)
    ● Else, we try all three operations:
        ○ Replace → 1 + f(i-1, j-1)
        ○ Delete → 1 + f(i-1, j)
        ○ Insert → 1 + f(i, j-1)
    Take the minimum of these three.
    Since there are overlapping subproblems, we store results in a DP table.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int i,int j,string &s1,string &s2,vector<vector<int>> &dp){
        //Memoization Approach
        //base case
        if(i<0) return j+1;  //if s1 exhausted insert remaining in s1
        if(j<0) return i+1; //if s2 exhausted delete remaining in s1

        if(dp[i][j] != -1) return dp[i][j];
        //char are same
        if(s1[i]==s2[j]){
            return dp[i][j] = f(i-1,j-1,s1,s2,dp);
        }
        //char are not same
        return dp[i][j] = 1+min(f(i,j-1,s1,s2,dp),min(f(i-1,j,s1,s2,dp),f(i-1,j-1,s1,s2,dp)));
    }

    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n,vector<int>(m,-1));
        return f(n-1,m-1,word1,word2,dp);
    }
};

int main(){
    string s1 = "horse";
    string s2 = "ros";
    Solution obj;
    cout << obj.minDistance(s1,s2);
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
    int f(int i,int j,string &s1,string &s2,vector<vector<int>> &dp){
        //Memoization Approach with 1 based indexing
        //base case
        if(i==0) return j;  //if s1 exhausted insert remaining in s1
        if(j==0) return i; //if s2 exhausted delete remaining in s1

        if(dp[i][j] != -1) return dp[i][j];
        //char are same
        if(s1[i-1]==s2[j-1]){
            return dp[i][j] = f(i-1,j-1,s1,s2,dp);
        }
        //char are not same
        return dp[i][j] = 1+min(f(i,j-1,s1,s2,dp),min(f(i-1,j,s1,s2,dp),f(i-1,j-1,s1,s2,dp)));
    }

    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,-1));
        return f(n,m,word1,word2,dp);
    }
};

int main(){
    string s1 = "horse";
    string s2 = "ros";
    Solution obj;
    cout << obj.minDistance(s1,s2);
    return 0;
}
*/

//Tabulation Approach
/*
Algorithm:
    In memoization, we used negative indices, which are not allowed in arrays.
    So we shift indices by 1.
    Define:
    ● dp[i][j] = minimum operations to convert S1[0..i-1] to S2[0..j-1]
    Base cases:
    ● dp[i][0] = i → delete all characters from S1
    ● dp[0][j] = j → insert all characters into S1
    Transitions:
    ● If S1[i-1] == S2[j-1]
        dp[i][j] = dp[i-1][j-1]
    ● Else
        dp[i][j] = 1 + min(dp[i-1][j-1], dp[i-1][j], dp[i][j-1])
    Answer is dp[n][m].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        //Tabulation Approach based on 1 based indexing
        //base case
        for(int i=0;i<=n;i++) dp[i][0] = i;
        for(int j=0;j<=m;j++) dp[0][j] = j;

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //char are same
                if(word1[i-1]==word2[j-1]){
                    dp[i][j] = dp[i-1][j-1];
                }
                //char are not same
                else{
                    dp[i][j] = 1+min(dp[i][j-1],
                                    min(dp[i-1][j],dp[i-1][j-1]));
                }
            }
        }
        return dp[n][m];
    }
};

int main(){
    string s1 = "horse";
    string s2 = "ros";
    Solution obj;
    cout << obj.minDistance(s1,s2);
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
    From the DP relation:
    dp[i][j] depends only on:
        ● dp[i-1][j-1]
        ● dp[i-1][j]
        ● dp[i][j-1]
    So we only need the previous row.
    Steps:
    1. Use two arrays: prev and cur
    2. Initialize prev[j] = j
    3. For each row i:
        ○ set cur[0] = i
        ○ compute remaining columns
    4. After each row, assign prev = cur
    5. Final answer is prev[m]
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<int> prev(m+1,0),cur(m+1,0);
        //Tabulation Approach based on 1 based indexing
        //with space optimization

        //base case
        for(int j=0;j<=m;j++) prev[j] = j;

        for(int i=1;i<=n;i++){
            cur[0] = i;
            for(int j=1;j<=m;j++){
                //char are same
                if(word1[i-1]==word2[j-1]){
                    cur[j] = prev[j-1];
                }
                //char are not same
                else{
                    cur[j] = 1+min(cur[j-1],min(prev[j],prev[j-1]));
                }
            }
            prev = cur;
        }
        return prev[m];
    }
};

int main(){
    string s1 = "horse";
    string s2 = "ros";
    Solution obj;
    cout << obj.minDistance(s1,s2);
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

