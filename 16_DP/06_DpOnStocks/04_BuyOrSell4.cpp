/*
Problem: 188. Best Time to Buy and Sell Stock IV
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/description/?utm=codolio"
==================================================
We are given stock prices for n days and allowed to perform at most K transactions.
Rules recap
● One transaction = buy + sell
● You must sell before buying again
● You cannot sell before buying
● Goal: maximize total profit

Input: k = 2, prices = [3,2,6,5,0,3]
Output: 7
Explanation: Buy on day 2 (price = 2) and sell on day 3 (price = 6), profit = 6-2 = 4.
Then buy on day 5 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
==================================================
*/

// Note:- This Question is exact same as previous the only change is inplace of 2 transaction we are allowed k transactions
// so just replace 2 with k and everything remains same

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

    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<vector<int>>> dp(n,vector<vector<int>>(2,vector<int>(k+1,-1)));
        return getAns(0,n,prices,1,k,dp);
    }
};

int main(){
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}
*/


/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2 * k+1)
    Each state (day, buy, cap) is computed once.
Space Complexity: O(N * 2 * k+1) + O(N)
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
    ● Final answer is dp[0][1][k]
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<vector<int>>> dp(n+1,vector<vector<int>>(2,vector<int>(k+1,0)));
        //base case
        // dp[n][0][0] = dp[n][1][0] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                for(int cap=k;cap>=1;cap--){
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
        return dp[0][1][k];
    }
};

int main(){
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2 * k+1)
    Each state (day, buy, cap) is computed once.
Space Complexity: O(N * 2 * k+1)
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
    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Tabulation with space optimization Approach
        //using 2 2D DP array inplace of 3D DP array
        vector<vector<int>> ahead(2,vector<int>(k+1,0));
        vector<vector<int>> cur(2,vector<int>(k+1,0));
        //base case (no need of writing as they are already 0)
        // dp[n][0][0] = dp[n][1][0] = 0;

        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                for(int cap=k;cap>=1;cap--){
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
        return ahead[1][k];
    }
};


int main(){
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2 * k+1)
Space Complexity: O(1)
    Only two 2 × k+1 arrays are used.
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
    int getAns(int idx,int n,vector<int> &prices,int transId,int k,vector<vector<int>> &dp){
        //base case
        if(idx==n || transId==2*k){
            return 0;
        }

        if(dp[idx][transId] != -1) return dp[idx][transId];
        int profit = 0;
        //0,2 transaction ID we will buy and
        //1,3 transaction id we will sell
        if(transId%2==0){
            profit = max(-prices[idx] + getAns(idx+1,n,prices,transId+1,k,dp), getAns(idx+1,n,prices,transId,k,dp));
        }else{
            profit = max(prices[idx] + getAns(idx+1,n,prices,transId+1,k,dp), getAns(idx+1,n,prices,transId,k,dp));
        }
        return dp[idx][transId] =  profit;
    }

    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(2*k,-1));
        return getAns(0,n,prices,0,k,dp);
    }
};

int main(){
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2*k)
    Each state (day, transId) is computed once.
Space Complexity: O(N * 2*k) + O(N)
    DP table + recursion stack
==================================================
*/


//Tabulation Approach (bottom-up)
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(2*k+1,0));

        for(int idx=n-1;idx>=0;idx--){
            for(int transId=2*k-1;transId>=0;transId--){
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
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2k)
    Each state (day, transId) is computed once.
Space Complexity: O(N * 2k)
    DP table
==================================================
*/

//Tabulation Approach With space optimization

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(int k,vector<int>& prices) {
        int n = prices.size();
        //Tabulation Approach with space Optimization 
        vector<int> ahead(2*k+1,0),cur(2*k+1,0);

        for(int idx=n-1;idx>=0;idx--){
            for(int transId=2*k-1;transId>=0;transId--){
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
    vector<int> prices = {2,4,1};
    int k = 2;
    Solution obj;
    cout << obj.maxProfit(k,prices);
    return 0;
}


/*
==================================================
Complexity Analysis:
Time Complexity: O(N * 2k)
    Each state (day, transId) is computed once.
Space Complexity: O(1)
==================================================
*/