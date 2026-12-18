/*
Problem: 714. Best Time to Buy and Sell Stock with Transaction Fee
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/description/?utm=codolio"
==================================================
We are given an array Arr[] where Arr[i] represents the stock price on day i.
We can buy and sell stocks multiple times, but we must follow these rules.
We must buy before selling. After selling, we are allowed to buy again.
Each complete transaction (buy + sell) has a fixed transaction fee that is deducted when we
sell.
Our goal is to find the maximum profit possible

Input: prices = [1,3,2,8,4,9], fee = 2
Output: 8
Explanation: The maximum profit can be achieved by:
- Buying at prices[0] = 1
- Selling at prices[3] = 8
- Buying at prices[4] = 4
- Selling at prices[5] = 9
The total profit is ((8 - 1) - 2) + ((9 - 4) - 2) = 8.
==================================================
*/

// Note:- This question is exact similar to Buy and Sell2
// Minor change is in sell condition where we need to remove fees from profit after each sell

//Memoization Approach
/*
Algorithm:
    We solve the problem using recursion and dynamic programming.
    At each day, we decide based on whether we are allowed to buy or need to sell.
    If buy = 1 (allowed to buy):
        ● Skip the day and move to the next day.
        ● Buy the stock today and move to sell state.
    If buy = 0 (allowed to sell):
        ● Skip the day and continue holding.
        ● Sell the stock today, subtract the transaction fee, and move to buy state.
    We store results in a DP table dp[ind][buy] to avoid recomputation.
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rec(int idx,int buy,vector<int>& prices,int fee,vector<vector<int>> &dp){
        //base case
        if(idx==prices.size()) return 0;

        if(dp[idx][buy] != -1) return dp[idx][buy];
        int profit = 0;
        if(buy){
            profit = max((-prices[idx] + rec(idx+1,0,prices,fee,dp)),rec(idx+1,1,prices,fee,dp));
        }else{
            profit = max(prices[idx]-fee + rec(idx+1,1,prices,fee,dp),rec(idx+1,0,prices,fee,dp));
        }
        return dp[idx][buy] = profit;
    }

    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(2,-1));
        return rec(0,1,prices,fee,dp);
    }
};

int main(){
    vector<int> prices = {1,3,2,8,4,9};
    int fee = 2;
    Solution obj;
    cout << obj.maxProfit(prices,fee);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(2*n)
    Each state (day, buy) is computed once.
Space Complexity: O(2*n) + O(n)
    DP table of size 2*n and recursion stack space
==================================================
*/



//Tabulation Approach (bottom-up)
/*
Algorithm:
    Create a 2D DP table dp[ind][buy].
    Base case: when ind = n, profit is 0.
    Fill the table from the last day to the first using the same transitions as memoization.
    The answer is dp[0][1], meaning starting on day 0 with permission to buy.
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(3,0));

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max((-prices[idx] + dp[idx+1][0]),dp[idx+1][1]);
                }else{
                    profit = max(prices[idx]-fee + dp[idx+1][1],dp[idx+1][0]);
                }
                dp[idx][buy] = profit;
            }
        }
        return dp[0][1];
    }
};

int main(){
    vector<int> prices = {1,3,2,8,4,9};
    int fee = 2;
    Solution obj;
    cout << obj.maxProfit(prices,fee);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(2*n)
    Each state (day, buy) is computed once.
Space Complexity: O(2*n)
    DP table of size 2*n
==================================================
*/

//Tabulation Approach with space optimization
/*
Algorithm:
    For each day, we only need the results from the next day.
    So instead of a full DP table, we use two arrays:
        ● ahead: stores next day results
        ● cur: stores current day results
    We iterate from last day to first and update values accordingly.
    The final answer is cur[0].
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        //Tabulation Approach with space optimization
        vector<int> ahead(2,0),curr(2,0);

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max((-prices[idx] + ahead[0]),ahead[1]);
                }else{
                    profit = max(prices[idx]-fee + ahead[1],ahead[0]);
                }
                curr[buy] = profit;
            }
            ahead = curr;
        }
        return ahead[1];
    }
};

int main(){
    vector<int> prices = {1,3,2,8,4,9};
    int fee = 2;
    Solution obj;
    cout << obj.maxProfit(prices,fee);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(2*n)
    Each state (day, buy) is computed once.
Space Complexity: O(1)
    3 1D DP table of size 2*2
==================================================
*/

