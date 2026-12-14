/*
Problem: 122. Best Time to Buy and Sell Stock II
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/description/?utm=codolio"
==================================================
You are given an integer array prices where prices[i] is the price of a given stock on the ith day.
On each day, you may decide to buy and/or sell the stock. You can only hold at most one share of the stock at any time. However, you can sell and buy the stock multiple times on the same day,
ensuring you never hold more than one share of the stock.
Find and return the maximum profit you can achieve.

Example 1:
Input: prices = [7,1,5,3,6,4]
Output: 7
Explanation: Buy on day 2 (price = 1) and sell on day 3 (price = 5), profit = 5-1 = 4.
Then buy on day 4 (price = 3) and sell on day 5 (price = 6), profit = 6-3 = 3.
Total profit is 4 + 3 = 7.
==================================================
*/

//Memoization Approach
/*
Algorithm:
    We solve this using recursion with memoization.
    On each day, we decide:
    ● Whether we can buy or must sell
    State is defined by:
    ● idx → current day
    ● buy → 1 means we can buy, 0 means we can sell
    ● base case
        ● if reach out of array, return 0
    ● check if dp[idx][buy] != -1 return dp[idx][buy]
    ● we will buy or sell on each index according to the buy value
        ● if buy is 1 menas we are allowed to buy
            ● take or not take (buy or not buy)
            ● buy = -prices[idx] + f(idx+1,0)
            ● not buy = 0 + f(idx+1,1)
            ● take profit as max of both value if buy is 1
        ● if buy is 0 means we are not allowed to buy but we are allowed to sell
            ● take or not take (sell or not sell)
            ● sell = prices[idx] + f(idx+1,1)
            ● not sell = 0 + f(idx+1,0)
            ● take profit as max of both value if buy is 0
    ● return dp[idx][buy] = profit 
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int idx,int buy,vector<int> &prices,vector<vector<int>> &dp){
        //base case
        if(idx == prices.size()) return 0;

        if(dp[idx][buy] != -1) return dp[idx][buy];
        //based on buy value take or not take
        int profit = 0;
        //if buy is 1 means you are allowed to buy
        if(buy){
            profit = max(-prices[idx]+ f(idx+1,0,prices,dp),
                        0 + f(idx+1,1,prices,dp));
        }else{
            profit = max(prices[idx]+ f(idx+1,1,prices,dp),
                        0 + f(idx+1,0,prices,dp));
        }
        return dp[idx][buy] = profit;
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(2,-1));
        return f(0,1,prices,dp);
    }
};

int main(){
    vector<int> prices = {7,1,5,3,6,4};
    Solution obj;
    cout << obj.maxProfit(prices);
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
    • Initialize DP table: Create a 2D array dp[n+1][2] initialized with 0.
    • Base case:
        • When idx == n (out of array bounds), profit is 0 (dp[n][0] = dp[n][1] = 0).
    • Iterate backwards: Loop idx from n - 1 down to 0, and buy from 0 to 1:
        • If buy is 1 (we are allowed to buy):
            • Take or not take (buy or not buy)
            • buy_stock = -prices[idx] + dp[idx+1][0]
            • not_buy = 0 + dp[idx+1][1]
            • Take profit as the max of both values
        • If buy is 0 (we are not allowed to buy, so we can sell):
            • Take or not take (sell or not sell)
            • sell_stock = prices[idx] + dp[idx+1][1]
            • not_sell = 0 + dp[idx+1][0]
            • Take profit as the max of both values
        • Store dp[idx][buy] = profit
    • Final Answer: Return dp[0][1] (maximum profit starting at day 0 with permission to buy).
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(2,0));
        //base case dp[idx][buy]
        dp[n][0] = dp[n][1] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max(-prices[idx]+ dp[idx+1][0],
                                0 + dp[idx+1][1]);
                }else{
                    profit = max(prices[idx]+ dp[idx+1][1],
                                0 + dp[idx+1][0]);
                }
                dp[idx][buy] = profit;
            }
        }
        return dp[0][1];
    }
};

int main(){
    vector<int> prices = {7,1,5,3,6,4};
    Solution obj;
    cout << obj.maxProfit(prices);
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
    • Initialize DP arrays: Create two 1D arrays ahead and cur of size 2, initialized with 0.
    • Base case:
        • When idx == n (out of array bounds), profit is 0 (ahead[0] = ahead[1] = 0).
    • Iterate backwards: Loop idx from n - 1 down to 0, and buy from 0 to 1:
        • If buy is 1 (we are allowed to buy):
            • Take or not take (buy or not buy)
            • buy_stock = -prices[idx] + ahead[0]
            • not_buy = 0 + ahead[1]
            • Take profit as the max of both values
        • If buy is 0 (we are not allowed to buy, so we can sell):
            • Take or not take (sell or not sell)
            • sell_stock = prices[idx] + ahead[1]
            • not_sell = 0 + ahead[0]
            • Take profit as the max of both values
        • Store cur[buy] = profit
    • Update state: After finishing the inner loop for day idx, shift ahead = cur so ahead holds the current day's results for the next iteration.
    • Final Answer: Return ahead[1] (maximum profit starting at day 0 with permission to buy).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation with space optimization approach
        vector<int> ahead(2,0),cur(2,0);
        //base case ahead[buy]
        ahead[0] = ahead[1] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max(-prices[idx]+ ahead[0],
                                0 + ahead[1]);
                }else{
                    profit = max(prices[idx]+ ahead[1],
                                0 + ahead[0]);
                }
                cur[buy] = profit;
            }
            ahead = cur;
        }
        return ahead[1];
    }
};


int main(){
    vector<int> prices = {7,1,5,3,6,4};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}
/*
==================================================
Complexity Analysis:
Time Complexity: O(2*n)
    Each state (day, buy) is computed once.
Space Complexity: O(1)
    2 1D DP table of size 2*2
==================================================
*/


//Tabulation Approach with space optimization of using only 4 variables
//it is same of last approach just in place of 2 1D array we use 4 variables

/*
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation space optimization approach with 4 variables
        int aheadBuy,aheadNotBuy,curBuy,curNotBuy;
        aheadBuy = aheadNotBuy = 0;
        //base case
        aheadNotBuy = aheadBuy = 0;
        for(int idx=n-1;idx>=0;idx--){
            curBuy = max(-prices[idx]+ aheadNotBuy,
                        0 + aheadBuy);
            curNotBuy = max(prices[idx]+ aheadBuy,
                             0 + aheadNotBuy);
            aheadBuy = curBuy;
            aheadNotBuy = curNotBuy;
        }
        return aheadBuy;
    }
};
*/