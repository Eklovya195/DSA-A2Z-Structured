/*
Problem: 322. Coin Change
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/coin-change/description/?utm=codolio"
==================================================
Problem Statement
Given an array coins[] of different denominations and an integer amount, return the
minimum number of coins required to make that amount.
You have infinite supply of each coin.
If it’s not possible, return -1.

Input: coins = [1,2,5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1
==================================================
*/

/*
    Why Greedy Fails ❌
    Greedy = always pick the largest coin first.
    Counter Example
    coins = [1, 5, 6, 9], amount = 11
    Greedy picks:
    ● 9 + 1 + 1 → 3 coins
    Optimal:
    ● 5 + 6 → 2 coins
    So greedy does not guarantee minimum coins.
*/

//Recursive Approach
/*
class Solution {
    const int M = 1e9;
public:
    int solve(int idx,vector<int> &coins,int amount){
        //base case
        if(idx==0){
            if(amount%coins[idx]==0){
                return amount/coins[idx];
            }
            return M;
        }

        //not pick
        int notPick = 0 + solve(idx-1,coins,amount);
        //pick
        int pick = M;
        if(coins[idx]<=amount){
            pick = 1 + solve(idx,coins,amount-coins[idx]);
        }
        return min(pick,notPick);
    }

    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        int ans = solve(n-1,coins,amount);
        return (ans!=M)?ans:-1;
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
    1. Make a table: Create a 2D array dp filled with -1 to save answers.
    2. Base case: At the first coin (idx == 0), if it divides amount evenly, 
        return amount / coins. 
        Else return a huge number M.
    3. Check saved: If dp[idx][amount] is not -1, return that saved answer right away.
    4. Pick or Skip: Find the minimum coins by 
        either skipping the coin (idx - 1) or 
        picking it (1 + solve with amount - coins[idx]).
    5. Save & Return: Save the smaller value in dp[idx][amount]. 
        At the end, return -1 if the answer is M (or more).
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9;
public:
    //Memoization Approach
    int solve(int idx,vector<int> &coins,int amount,vector<vector<int>> &dp){
        //base case
        if(idx==0){
            if(amount%coins[idx]==0){
                return amount/coins[idx];
            }
            return M;
        }

        if(dp[idx][amount]!=-1) return dp[idx][amount];
        //not pick
        int notPick = 0 + solve(idx-1,coins,amount,dp);
        //pick
        int pick = M;
        if(coins[idx]<=amount){
            pick = 1 + solve(idx,coins,amount-coins[idx],dp);
        }
        return dp[idx][amount] = min(pick,notPick);
    }

    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        //memoization
        vector<vector<int>> dp(n,vector<int>(amount+1,-1));
        int ans = solve(n-1,coins,amount,dp);
        return (ans!=M)?ans:-1;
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
    1. Make a table: Create a 2D array dp[n][amount + 1] filled with 0.
    2. Base row: Fill the first row (idx = 0). 
        If t divides evenly by coins[0], set dp[0][t] = t / coins[0], 
        else set it to M.
    3. Loop states: Run two loops: 
        idx from 1 to n - 1, and 
        target t from 0 to amount.
    4. Pick or Skip: 
        Set dp[idx][t] to the minimum of skipping (dp[idx - 1][t]) or picking (1 + dp[idx][t - coins[idx]] if coins[idx] <= t).
    5. Return answer: 
        Check dp[n - 1][amount]. 
        If it is M (or more), return -1, 
        else return the value.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9;
public:
    //Tabulation Approach
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        //memoization
        vector<vector<int>> dp(n,vector<int>(amount+1,0));
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                dp[0][t] = t/coins[0];
            }
            else dp[0][t] = M;
        }
        //pick or notpick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //not pick
                int notPick = 0 + dp[idx-1][t];
                //pick
                int pick = M;
                if(coins[idx]<=t){
                    pick = 1 + dp[idx][t-coins[idx]];
                }
                dp[idx][t] = min(pick,notPick);
            }
        }
        int ans = dp[n-1][amount];
        return (ans!=M)?ans:-1;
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
   From the relation
    dp[i][s] = dp[i-1][s] || dp[i-1][s-arr[i]],
    we only need the previous row.
    ● Use a 1D boolean array prev.
    ● Initialize prev[0] = true.
    ● If arr[0] <= totSum, set prev[arr[0]] = true.
    ● For each element, build a new cur array using prev.
    ● After processing all elements, check all achievable sums and compute the minimum difference.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9;
public:
    //Tabulation Approach with space optimization
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        //memoization
        vector<int> prev(amount+1,0),curr(amount+1,0);
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                prev[t] = t/coins[0];
            }
            else prev[t] = M;
        }
        //pick or notpick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //not pick
                int notPick = 0 + prev[t];
                //pick
                int pick = M;
                if(coins[idx]<=t){
                    pick = 1 + curr[t-coins[idx]];
                }
                curr[t] = min(pick,notPick);
            }
            prev = curr;
        }
        int ans = prev[amount];
        return (ans!=M)?ans:-1;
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


//Tabulation with space optimisation and single array use
//We can reuse the same row because coins can be used unlimited times.
//as we are moving left to right we need prev only in case of notPick and 
// that is present in curr in right side and not updated

#include <bits/stdc++.h>
using namespace std;

class Solution {
    const int M = 1e9;
public:
    //Tabulation Approach with space optimization and single array used
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        //memoization
        vector<int> dp(amount+1,0);
        //base case
        for(int t=0;t<=amount;t++){
            if(t%coins[0]==0){
                dp[t] = t/coins[0];
            }
            else dp[t] = M;
        }
        //pick or notpick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=amount;t++){
                //not pick
                int notPick = 0 + dp[t]; // Old value (acts as prev[t])
                //pick
                int pick = M;
                if(coins[idx]<=t){
                    pick = 1 + dp[t-coins[idx]]; // Updated value (acts as curr[t - coin])
                }
                dp[t] = min(pick,notPick);
            }
        }
        int ans = dp[amount];
        return (ans!=M)?ans:-1;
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