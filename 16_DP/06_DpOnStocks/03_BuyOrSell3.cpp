/*
Problem: 123. Best Time to Buy and Sell Stock III
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/?utm=codolio"
==================================================
We are given an array Arr[] of length n where Arr[i] represents the stock price on day i.
Rules:
● We can buy and sell the stock multiple times.
● To sell, we must have bought the stock before.
● We cannot hold more than one stock at a time.
● We can do at most 2 transactions (one transaction = one buy + one sell).
We need to find the maximum profit.

Input: prices = [3,3,5,0,0,3,1,4]
Output: 6
Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
==================================================
*/

//Memoization Approach
/*
Algorithm:
    We solve this using recursion with memoization.
    On each day, we decide:
    ● Whether we can buy or must sell
    ● How many transactions are still left
    State is defined by:
        ● ind → current day
        ● buy → 1 means we can buy, 0 means we can sell
        ● cap → remaining transactions
    Algorithm
    ● If we reach the end of days or cap == 0, profit is 0
    ● If buy == 1:
        ○ Skip the day
        ○ Buy the stock
    ● If buy == 0:
        ○ Skip the day
        ○ Sell the stock and reduce transaction count
    ● Take the maximum of choices
    ● Store results in a 3D DP array to avoid recomputation
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int getAns(int idx,int n,vector<int> &prices,int buy,int cap,vector<vector<vector<int>>> &dp){
        //base case
        if(idx==n || cap==0){
            return 0;
        }

        if(dp[idx][buy][cap] != -1) return dp[idx][buy][cap];
        int profit = 0;
        if(buy){
            profit = max(-prices[idx] + getAns(idx+1,n,prices,0,cap,dp), getAns(idx+1,n,prices,1,cap,dp));
        }else{
            profit = max(prices[idx] + getAns(idx+1,n,prices,1,cap-1,dp), getAns(idx+1,n,prices,0,cap,dp));
        }
        return dp[idx][buy][cap] =  profit;
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<vector<int>>> dp(n,vector<vector<int>>(2,vector<int>(3,-1)));
        return getAns(0,n,prices,1,2,dp);
    }
};

int main(){
    vector<int> prices = {3,3,5,0,0,3,1,4};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2 * 3)
    Each state (day, buy, cap) is computed once.
Space Complexity: O(N * 2 * 3) + O(N)
    DP table + recursion stack
==================================================
*/


//Tabulation Approach (bottom-up)
/*
Algorithm:
    We convert the memoization into a bottom-up DP.
    ● Create a DP table dp[ind][buy][cap]
    ● Base cases are already 0 when:
        ○ ind == n
        ○ cap == 0
    ● Fill table from last day to first day
    ● For each state, apply the same buy/sell logic
    ● Final answer is dp[0][0][2]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<vector<int>>> dp(n+1,vector<vector<int>>(2,vector<int>(3,0)));
        //base case
        // dp[n][0][0] = dp[n][1][0] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                for(int cap=2;cap>=1;cap--){
                    int profit = 0;
                    if(buy){
                        profit = max(-prices[idx] + dp[idx+1][0][cap], dp[idx+1][1][cap]);
                    }else{
                        profit = max(prices[idx] + dp[idx+1][1][cap-1], dp[idx+1][0][cap]);
                    }
                    dp[idx][buy][cap] =  profit;
                }
            }
        }
        return dp[0][1][2];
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
Time Complexity: O(N * 2 * 3)
    Each state (day, buy, cap) is computed once.
Space Complexity: O(N * 2 * 3)
    DP table
==================================================
*/

//Tabulation Approach with space optimization
/*
Algorithm:
    We observe that only the next day values are needed.
    ● Use two 2D arrays:
        ○ ahead → represents dp[idx+1]
        ○ cur → represents dp[idx]
    ● Update cur using ahead
    ● After each day, copy cur to ahead
    Final answer is ahead[1][2] || ahead[0][2]
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation with space optimization Approach
        //using 2 2D DP array inplace of 3D DP array
        vector<vector<int>> ahead(2,vector<int>(3,0));
        vector<vector<int>> cur(2,vector<int>(3,0));
        //base case (no need of writing as they are already 0)
        // dp[n][0][0] = dp[n][1][0] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                for(int cap=2;cap>=1;cap--){
                    int profit = 0;
                    if(buy){
                        profit = max(-prices[idx] + ahead[0][cap], ahead[1][cap]);
                    }else{
                        profit = max(prices[idx] + ahead[1][cap-1], ahead[0][cap]);
                    }
                    cur[buy][cap] =  profit;
                }
                ahead = cur;
            }
        }
        return ahead[1][2];
    }
};


int main(){
    vector<int> prices = {1,2,3,4,5};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}

*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2 * 3)
Space Complexity: O(1)
    Only two 2 × 3 arrays are used.
==================================================
*/



// Method-2 : dp(n*4)
//Memoization Approach
/*
Algorithm:
    In place of buy and remaining transaction
    we will use 4 transaction id
    transId = 0   1    2   3
              buy sell buy sell
    if(transId is even) buy condition apply
    else sell consition apply 
    take maximum of all condition
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int getAns(int idx,int n,vector<int> &prices,int transId,vector<vector<int>> &dp){
        //base case
        if(idx==n || transId==4){
            return 0;
        }

        if(dp[idx][transId] != -1) return dp[idx][transId];
        int profit = 0;
        //0,2 transaction ID we will buy and
        //1,3 transaction id we will sell
        if(transId%2==0){
            profit = max(-prices[idx] + getAns(idx+1,n,prices,transId+1,dp), getAns(idx+1,n,prices,transId,dp));
        }else{
            profit = max(prices[idx] + getAns(idx+1,n,prices,transId+1,dp), getAns(idx+1,n,prices,transId,dp));
        }
        return dp[idx][transId] =  profit;
    }

    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(4,-1));
        return getAns(0,n,prices,0,dp);
    }
};

int main(){
    vector<int> prices = {3,3,5,0,0,3,1,4};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 4)
    Each state (day, transId) is computed once.
Space Complexity: O(N * 4) + O(N)
    DP table + recursion stack
==================================================
*/


//Tabulation Approach (bottom-up)
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(5,0));

        for(int idx=n-1;idx>=0;idx--){
            for(int transId=3;transId>=0;transId--){
                int profit = 0;
                //0,2 transaction ID we will buy and
                //1,3 transaction id we will sell
                if(transId%2==0){
                    profit = max(-prices[idx] + dp[idx+1][transId+1], dp[idx+1][transId]);
                }else{
                    profit = max(prices[idx] + dp[idx+1][transId+1], dp[idx+1][transId]);
                }
                dp[idx][transId] =  profit;
            }
        }
        return dp[0][0];
    }
};

int main(){
    vector<int> prices = {3,3,5,0,0,3,1,4};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 4)
    Each state (day, transId) is computed once.
Space Complexity: O(N * 4)
    DP table
==================================================
*/

//Tabulation Approach With space optimization
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach with space Optimization 
        vector<int> ahead(5,0),cur(5,0);

        for(int idx=n-1;idx>=0;idx--){
            for(int transId=3;transId>=0;transId--){
                int profit = 0;
                //0,2 transaction ID we will buy and
                //1,3 transaction id we will sell
                if(transId%2==0){
                    profit = max(-prices[idx] + ahead[transId+1], ahead[transId]);
                }else{
                    profit = max(prices[idx] + ahead[transId+1], ahead[transId]);
                }
                cur[transId] =  profit;
            }
            ahead = cur;
        }
        return ahead[0];
    }
};

int main(){
    vector<int> prices = {3,3,5,0,0,3,1,4};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 4)
    Each state (day, transId) is computed once.
Space Complexity: O(1)
==================================================
*/