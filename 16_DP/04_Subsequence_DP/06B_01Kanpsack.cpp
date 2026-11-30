/*
Problem: 0 - 1 Knapsack Problem
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1"
==================================================
Given two arrays, val[] and wt[], where each element represents the value and weight of an item respectively, 
and an integer W representing the maximum capacity of the knapsack (the total weight it can hold).
Put the items into the knapsack such that the total value obtained is maximum without exceeding the capacity W.

Input: W = 4, val[] = [1, 2, 3], wt[] = [4, 5, 1]
Output: 3
Explanation: Choose the last item, which weighs 1 unit and has a value of 3.
==================================================
*/

//Memoization Approach
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int solve(int i,vector<int> &val,vector<int> &wt,int W,vector<vector<int>> &dp){
        //Memoization Approach
        //base case
        if(i==0){
            if(wt[0]<=W){
                return val[0];
            }
            return 0;
        }
        if(dp[i][W]!=-1) return dp[i][W];
        
        //not pick
        int notPick = solve(i-1,val,wt,W,dp);
        //pick
        int pick = 0;
        if(wt[i]<=W){
            pick = val[i] + solve(i-1,val,wt,W-wt[i],dp);
        }
        return dp[i][W] = max(pick,notPick);
    }
  
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        //using dp method
        int n = val.size();
        vector<vector<int>> dp(n,vector<int>(W+1,-1));
        return solve(n-1,val,wt,W,dp);
    }
};


int main() {
    vector<int> val = {1, 2, 3};
    vector<int> wt = {4,5,1};
    int W = 4;
    Solution obj;
    cout << obj.knapsack(W,val,wt);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × W)
    we need to check all possibilities
Space Complexity: O(n × W) + O(n)
    DP table + recursion stack.
==================================================
*/

//Memoization -> Tabulation Steps:
    // 1.Declare Base cases
    // 2. Compress all states in for loop
    // 3.copy the recurrence and return 
//Thumb Rule: whatever you have written for memoization, its opposite for tabulation
//Tabulation Approach

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach 
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        //using dp method
        int n = val.size();
        vector<vector<int>> dp(n+1,vector<int>(W+1,0));
        //base case
        for(int w=wt[0];w<=W;w++){
            dp[0][w] = val[0];
        }
        //pick or not pick
        for(int i=1;i<n;i++){
            for(int w=0;w<=W;w++){
                //not pick
                int notPick = dp[i-1][w];
                //pick
                int pick = 0;
                if(wt[i]<=w){
                    pick = val[i] + dp[i-1][w-wt[i]];
                }
                dp[i][w] = max(pick,notPick);
            }
        }
        return dp[n-1][W];
    }
};


int main() {
    vector<int> val = {1, 2, 3};
    vector<int> wt = {4,5,1};
    int W = 4;
    Solution obj;
    cout << obj.knapsack(W,val,wt);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × W)
Space Complexity: O(n × W)
==================================================
*/

//Tabulation with Space Optimization
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach with space optimization
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        //using dp method
        int n = val.size();
        vector<int> prev(W+1,0);
        vector<int> curr(W+1,0);
        //base case
        for(int w=wt[0];w<=W;w++){
            prev[w] = val[0];
        }
        //pick or not pick
        for(int i=1;i<n;i++){
            for(int w=0;w<=W;w++){
                //not pick
                int notPick = prev[w];
                //pick
                int pick = 0;
                if(wt[i]<=w){
                    pick = val[i] + prev[w-wt[i]];
                }
                curr[w] = max(pick,notPick);
            }
            prev = curr;
        }
        return prev[W];
    }
};

int main() {
    vector<int> val = {1, 2, 3};
    vector<int> wt = {4,5,1};
    int W = 4;
    Solution obj;
    cout << obj.knapsack(W,val,wt);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × n)
Space Complexity: O(2*n)
==================================================
*/

//Tabulation with single array using 
/*
    Here we don't need curr array as if we are filling prev array for next row from right to left
    then we only need left elements of same array so we are filling it from right to left 
*/
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach with space optimization single array
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        //using dp method
        int n = val.size();
        vector<int> prev(W+1,0);
        //base case
        for(int w=wt[0];w<=W;w++){
            prev[w] = val[0];
        }
        //pick or not pick
        for(int i=1;i<n;i++){
            for(int w=W;w>=0;w--){
                //not pick
                int notPick = prev[w];
                //pick
                int pick = 0;
                if(wt[i]<=w){
                    pick = val[i] + prev[w-wt[i]];
                }
                prev[w] = max(pick,notPick);
            }
        }
        return prev[W];
    }
};

int main() {
    vector<int> val = {1, 2, 3};
    vector<int> wt = {4,5,1};
    int W = 4;
    Solution obj;
    cout << obj.knapsack(W,val,wt);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × n)
Space Complexity: O(n)
==================================================
*/