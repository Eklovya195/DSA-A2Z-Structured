/*
Problem: 309. Best Time to Buy and Sell Stock with Cooldown
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/description/?utm=codolio"
==================================================
We are given an array Arr[] where Arr[i] represents the stock price on day i.
We can buy and sell the stock multiple times but with some rules.
We must buy before selling. After selling, we cannot buy on the very next day because of the
cooldown rule.
Our task is to find the maximum profit that can be earned

Example 1:
Input: prices = [1,2,3,0,2]
Output: 3
Explanation: transactions = [buy, sell, cooldown, buy, sell]
==================================================
*/

// Note:- This question is exact similar to Buy and Sell2
// Minor change is in sell condition just check that its index changes from idx+1 to idx+2

//Memoization Approach
/*
Algorithm:
    We process the array day by day using recursion.
    At each day, we track whether we are allowed to buy or sell.
    If buying is allowed:
    ● Option 1: Skip the day.
    ● Option 2: Buy the stock and move to sell state.
    If selling is allowed:
    ● Option 1: Skip the day.
    ● Option 2: Sell the stock and move two days ahead because of cooldown.
    We use a DP table dp[ind][buy] to store results so the same state is not recalculated.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int getAns(int idx,vector<int> &prices,int buy,vector<vector<int>> &dp){
        //base case
        if(idx >= prices.size()) return 0;

        if(dp[idx][buy] != -1) return dp[idx][buy];
        int profit = 0;
        if(buy){
            profit = max(-prices[idx]+getAns(idx+1,prices,0,dp),getAns(idx+1,prices,1,dp));
        }else{
            profit = max(prices[idx]+getAns(idx+2,prices,1,dp),getAns(idx+1,prices,0,dp));
        }
        return dp[idx][buy] = profit;
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<vector<int>> dp(n,vector<int>(2,-1));
        //Memoization Approach
        return getAns(0,prices,1,dp);
    }
};

int main(){
    vector<int> prices = {1,2,3,0,2};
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
    We convert recursion into iteration.
    We create a DP table dp[ind][buy] where ind goes from last day to first.
    Base case: after the last day, profit is 0.
    We fill the table backwards using the same transitions as memoization.
    The final answer is dp[0][0]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+2,vector<int>(2,0));
        //base case dp[idx][buy]
        // dp[n][0] = dp[n][1] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max(-prices[idx]+ dp[idx+1][0],
                                0 + dp[idx+1][1]);
                }else{
                    profit = max(prices[idx]+ dp[idx+2][1],
                                0 + dp[idx+1][0]);
                }
                dp[idx][buy] = profit;
            }
        }
        return dp[0][1];
    }
};

int main(){
    vector<int> prices = {1,2,3,0,2};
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
    For each day, we only need results from the next one or two days.
    So instead of a full DP table, we keep only three arrays:
    ● cur for current day
    ● front1 for next day
    ● front2 for day after next
    We iterate from last day to first and update these arrays.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation with space optimization approach
        vector<int> ahead1(2,0),cur(2,0),ahead2(2,0);
        //base case ahead[buy]

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                int profit = 0;
                if(buy){
                    profit = max(-prices[idx]+ ahead1[0],
                                0 + ahead1[1]);
                }else{
                    profit = max(prices[idx]+ ahead2[1],
                                0 + ahead1[0]);
                }
                cur[buy] = profit;
            }
            ahead2 = ahead1;
            ahead1 = cur;
        }
        return cur[1];
    }
};


int main(){
    vector<int> prices = {1,2,3,0,2};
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
    3 1D DP table of size 2*2
==================================================
*/

