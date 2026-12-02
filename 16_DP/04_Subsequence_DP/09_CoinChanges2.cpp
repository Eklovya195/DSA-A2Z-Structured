/*
Problem: 518. Coin Change II
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/coin-change-ii/description/?utm=codolio"
==================================================
Problem Statement
We are given an array Arr of N distinct coin denominations and an integer Target. We have
an infinite supply of each coin. Our task is to count the total number of different ways to
form the target sum using these coins.
Order of coins does not matter

Input: amount = 5, coins = [1,2,5]
Output: 4
Explanation: there are four ways to make up the amount:
5=5
5=2+2+1
5=2+1+1+1
5=1+1+1+1+1
==================================================
*/

//Thumb Rule :- if you say you can use any no infinite time then always we need to use idx not idx-1 in recursive approach
//Recursive Approach
/*
class Solution {
public:
    int solve(int idx,vector<int> &coins,int amount){
        //base case
        if(idx==0){
            if(amount%coins[idx]==0) return 1;
            else return 0;
        }
        //not pick
        int notPick = solve(idx-1,coins,amount);
        //pick 
        int pick = 0;
        if(coins[idx]<=amount){
            pick = solve(idx,coins,amount-coins[idx]);
        }
        return pick+notPick;
    }

    int change(int amount, vector<int>& coins) {
        return solve(n-1,coins,amount);
    }
};

    Time Complexity of this approach is way more than >>>>O(2^n) and space Complexity is >>>>O(n)
    because here we are using same idx in recursion in take case
*/

/*
Key DP Idea
    At every step:
    ● Either pick a coin (stay on same index, reduce amount)
    ● Or don’t pick it (try other coins)
    We want the minimum count, not the number of ways.
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
    f(idx,amount)
Algorithm:
    This is a classic unbounded knapsack / coin change counting problem.
    We define a recursive function
    countWaysToMakeChangeUtil(ind, T)
    which returns the number of ways to form sum T using coins from index 0 to ind.
    Base case:
    ● If ind == 0, we can only use the first coin.
    ● If T is divisible by arr[0], there is exactly 1 way.
    ● Otherwise, there are 0 ways.
    At each index, we have two choices:
    ● Not Taken: Do not use current coin → move to ind-1
    ● Taken: Use current coin → stay at ind and reduce T by arr[ind]
    We store results in a DP table dp[ind][T] to avoid recomputation.
    Final answer is countWaysToMakeChange(n-1, target).
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int solve(int idx,vector<int> &coins,int amount,vector<vector<int>> &dp){
        //base case
        if(idx==0){
            if(amount%coins[idx]==0) return 1;
            else return 0;
        }
        if(dp[idx][amount]!=-1) return dp[idx][amount];
        //not pick
        int notPick = solve(idx-1,coins,amount,dp);
        //pick 
        int pick = 0;
        if(coins[idx]<=amount){
            pick = solve(idx,coins,amount-coins[idx],dp);
        }
        return dp[idx][amount] = pick+notPick;
    }

    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n,vector<int>(amount+1,-1));
        return solve(n-1,coins,amount,dp);
    }
};

int main(){
    vector<int> coins = {1,2,5};
    int amount = 5;
    Solution obj;
    cout << obj.change(amount,coins);
    return 0;
}
*/


/*
==================================================
Complexity Analysis:
Time Complexity: O(N*amount)
    There are N*amount states, each solved once.
Space Complexity: O(N*amount) + O(amount)
    DP table plus recursion stack depth.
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
    We convert the memoization approach into an iterative DP solution
    Create a DP table:
    dp[ind][target] = number of ways to form target using coins from 0 to ind.
    Initialization:
    ● For ind = 0, if target is divisible by arr[0], set dp[0][target] = 1.
    Transition:
    ● Not Taken: dp[ind-1][target]
    ● Taken: dp[ind][target - arr[ind]] (same row because coins are unlimited)
    Final answer is dp[n-1][T].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    using ll = unsigned long long;
public:
    //Tabulation Approach
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<ll>> dp(n,vector<ll>(amount+1,0));
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                dp[0][t] = 1;
            }
        }
        //pick and not pick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //notpick 
                ll notPick = dp[idx-1][t];
                //pick
                ll pick = 0;
                if(coins[idx]<=t){
                    pick = dp[idx][t-coins[idx]];
                }
                dp[idx][t] = pick+notPick;
            }
        }
        return dp[n-1][amount];
    }
};

int main(){
    vector<int> coins = {1,2,5};
    int amount = 11;
    Solution obj;
    cout << obj.coinChange(coins,amount);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*amount)
    Two nested loops.
Space Complexity: O(N*amount)
    DP table stores results for all cells
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm
   From the relation:
    dp[idx][target] = dp[idx-1][target] + dp[idx][target - coins[idx]]
    We observe:
    ● We only need the previous row and the current row.
    Steps:
    ● Initialize a 1D array prev for the first coin.
    ● For each next coin, build a curr array using prev and itself.
    ● After processing a coin, assign curr to prev.
    Final answer is prev[amount].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    using ll = unsigned long long;
public:
    //Tabulation Approach with space optimization
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<ll> prev(amount+1,0),curr(amount+1,0);
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                prev[t] = 1;
            }
        }
        //pick and not pick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //notpick 
                ll notPick = prev[t];
                //pick
                ll pick = 0;
                if(coins[idx]<=t){
                    pick = curr[t-coins[idx]];
                }
                curr[t] = pick+notPick;
            }
            prev = curr;
        }
        return prev[amount];
    }
};

int main(){
    vector<int> coins = {1,2,5};
    int amount = 11;
    Solution obj;
    cout << obj.coinChange(coins,amount);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*amount)
    Two nested loops.
Space Complexity: O(2*amount)
    Only one row is stored at any time
==================================================
*/


//Tabulation with space optimization and single array use
//We can reuse the same row because coins can be used unlimited times.
//as we are moving left to right we need prev only in case of notPick and 
// that is present in curr in right side and not updated

#include <bits/stdc++.h>
using namespace std;

class Solution {
    using ll = unsigned long long;
public:
    //Tabulation Approach with space optimization of single array
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<ll> dp(amount+1,0);
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                dp[t] = 1;
            }
        }
        //pick and not pick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //notpick 
                ll notPick = dp[t];
                //pick
                ll pick = 0;
                if(coins[idx]<=t){
                    pick = dp[t-coins[idx]];
                }
                dp[t] = pick+notPick;
            }
        }
        return dp[amount];
    }
};

int main(){
    vector<int> coins = {1,2,5};
    int amount = 11;
    Solution obj;
    cout << obj.coinChange(coins,amount);
    return 0;
}
/*
==================================================
Complexity Analysis:
Time Complexity: O(N*amount)
    Two nested loops.
Space Complexity: O(amount)
    Only one row is stored at any time
==================================================
*/