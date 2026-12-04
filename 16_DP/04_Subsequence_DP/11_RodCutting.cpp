/*
Problem: Rod Cutting
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/rod-cutting0840/1"
==================================================
Problem Statement
We are given a rod of length N inches and an array price[], where price[i] represents the
value of a rod piece of length (i + 1) inches.
We can cut the rod into any number of pieces (or not cut it at all) and sell the pieces.
Our goal is to maximize the total value obtained by cutting and selling the rod.
This problem is an unbounded knapsack problem because:
● Each rod length can be used multiple times.
● We want to maximize value under a length constraint

Input: price[] = [1, 5, 8, 9, 10, 17, 17, 20]
Output: 22
Explanation: The maximum obtainable value is 22 by cutting in two pieces of lengths 2 and 6, i.e., 5 + 17 = 22.
==================================================
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
    f(idx,N)
Algorithm:
    Define a function f(ind, len) that returns the maximum value we can obtain using rod
    lengths from index 0 to ind to form total length len.
    Base case:
    ● If ind == 0, only rod of length 1 is available.
    ● We can cut it len times.
    ● Value = len * price[0].
    Choices at index ind:
    ● Not Take: do not use current rod length
    → f(ind-1, len)
    ● Take: use current rod length (ind+1) and stay at same index
    → price[ind] + f(ind, len - (ind+1))
    (only if (ind+1) <= len)
    We store results in dp[ind][len] to avoid recomputation
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int rec(int idx,vector<int> &price,int tar,vector<vector<int>> &dp){
        if(idx==0){
             return tar*price[0];
        }
        
        if(dp[idx][tar]!=-1) return dp[idx][tar];
        //nottake
        int notPick = 0 + rec(idx-1,price,tar,dp);
        //pick
        int pick = 0;
        int rodlen = idx+1;
        if(rodlen<=tar){
            pick = price[idx] + rec(idx,price,tar-rodlen,dp);
        }
        return dp[idx][tar] = max(pick,notPick);
    }
  
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n,vector<int>(n+1,-1));
        return rec(n-1,price,n,dp);
    }
};

int main(){
    vector<int> price = {3, 5, 8, 9, 10, 17, 17, 20};
    Solution obj;
    cout << obj.cutRod(price);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N × N)
    Each state (ind, length) is computed once.
Space Complexity: O(N × N) + O(N)
    We use a 2D DP table + Recursion Stack
==================================================
*/

//Memoization -> Tabulation Steps:
    // 1.Declare Base cases
    // 2. Compress all states in for loop for all changing variables
    // 3.copy the recurrence and return 
//Thumb Rule: whatever you have written for memoization, its opposite for tabulation
//Tabulation Approach
/*
Algorithm:
    This is the bottom-up version of the memoization approach.
    We create a DP table:
    dp[ind][len] = maximum value using rod lengths up to ind for total length len.
    Initialization:
    ● For ind = 0,
    dp[0][len] = len * price[0] because rod length 1 can be used repeatedly.
    Transition:
    ● Not Take: dp[ind-1][len]
    ● Take: price[ind] + dp[ind][len - (ind+1)]
    Final answer is dp[n-1][n].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n,vector<int>(n+1,0));
        //base case
        for(int t=0;t<=n;t++) dp[0][t] = t*price[0];

        //take or not take
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=n;t++){
                //nottake
                int notPick = 0 + dp[idx-1][t];
                //pick
                int pick = 0;
                int rodlen = idx+1;
                if(rodlen<=t){
                    pick = price[idx] + dp[idx][t-rodlen];
                }
                dp[idx][t] = max(pick,notPick);
            }
        }
        return dp[n-1][n];
    }
};

int main(){
    vector<int> price = {3, 5, 8, 9, 10, 17, 17, 20};
    Solution obj;
    cout << obj.cutRod(price);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N × N)
    Each state (ind, length) is computed once.
Space Complexity: O(N × N)
    We use a 2D DP table 
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm
    From the relation:
    dp[ind][len] = max(dp[ind-1][len],
    price[ind] + dp[ind][len - (ind+1)])
    We observe:
    ● We only need the previous row and current row.
    ● So we can reduce space to 1D DP.
    Steps:
    ● Initialize a 1D array for the first rod length.
    ● Update the same array for each rod length.
    ● Since it is unbounded, we can reuse current row values.
    Final answer will be stored in prev[n]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<int> prev(n+1,0),curr(n+1,0);
        //base case
        for(int t=0;t<=n;t++) prev[t] = t*price[0];

        //take or not take
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=n;t++){
                //nottake
                int notPick = 0 + prev[t];
                //pick
                int pick = 0;
                int rodlen = idx+1;
                if(rodlen<=t){
                    pick = price[idx] + curr[t-rodlen];
                }
                curr[t] = max(pick,notPick);
            }
            prev = curr;
        }
        return prev[n];
    }
};

int main(){
    vector<int> price = {3, 5, 8, 9, 10, 17, 17, 20};
    Solution obj;
    cout << obj.cutRod(price);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N × N)
    Each state (ind, length) is computed once.
Space Complexity: O(2 × N)
    We use 2 1D DP table 
==================================================
*/


//Tabulation with space optimization and single array use

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<int> dp(n+1,0);
        //base case
        for(int t=0;t<=n;t++) dp[t] = t*price[0];

        //take or not take
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=n;t++){
                //nottake
                int notPick = 0 +dp[t];
                //pick
                int pick = 0;
                int rodlen = idx+1;
                if(rodlen<=t){
                    pick = price[idx] + dp[t-rodlen];
                }
                dp[t] = max(pick,notPick);
            }
        }
        return dp[n];
    }
};

int main(){
    vector<int> price = {3, 5, 8, 9, 10, 17, 17, 20};
    Solution obj;
    cout << obj.cutRod(price);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N × N)
    Each state (ind, length) is computed once.
Space Complexity: O(N)
    We use a 1D DP table.
==================================================
*/