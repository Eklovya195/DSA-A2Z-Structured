/*
Problem: 121. Best Time to Buy and Sell Stock
Platform: DP / Striver A2Z
Difficulty: Easy
Practice Link: "https://leetcode.com/problems/best-time-to-buy-and-sell-stock/?utm=codolio"
==================================================
We are given an array Arr[] of length n where Arr[i] represents the stock price on day i.
We are allowed to buy and sell the stock only once.
The selling day must be the same day or after the buying day.
Our task is to find the maximum profit possible.
If no profit is possible, return 0.

Example 1:
prices = [7,1,5,3,6,4]
Buy at price 1 (day 2) and sell at price 6 (day 5).
Profit = 6 - 1 = 5.
==================================================
*/

//Brute Force
/*
Algorithm:
    We try all possible buy and sell day pairs and calculate profit for each valid pair.
    Steps:
    ● Initialize maxProfit = 0
    ● Loop day i from 0 to n-2 as buying day
    ● Loop day j from i+1 to n-1 as selling day
    ● Calculate profit = prices[j] - prices[i]
    ● Update maxProfit if profit is greater
    ● Return maxProfit
    This checks every possible transaction
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int maxProfit = 0;

        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                int profit = prices[j]-prices[i];
                maxProfit = max(maxProfit,profit);
            }
        }
        return maxProfit;
    }
};

int main(){
    vector<int> prices = {7,6,4,3,1};
    Solution obj;
    cout << obj.maxProfit(prices);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    Two nested loops check all buy-sell pairs.
Space Complexity: O(1)
    Only variables are used, no extra data structures.
==================================================
*/



//Optimal Approach
/*
Algorithm:
    Instead of checking all pairs, we track the minimum price seen so far.
    Idea:
    ● If we sell on day i, the best buy day is the day with the minimum price before day i
    ● Keep updating the minimum price
    ● At each day, calculate profit if sold today
    ● Track the maximum profit
    Steps:
        ● Initialize minPrice = INT_MAX
        ● Initialize maxProfit = 0
        ● Traverse prices from left to right
        ● Update minPrice if current price is smaller
        ● Calculate profit = prices[i] - minPrice
        ● Update maxProfit
        ● Return maxProfit
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int minPrice = INT_MAX;
        int maxProfit = 0;

        for(int i=0;i<n;i++){
            minPrice = min(minPrice,prices[i]);
            maxProfit = max(prices[i]-minPrice,maxProfit);
        }
        return maxProfit;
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
Time Complexity: O(n)
    Single pass through the array.
Space Complexity: O(1)
    Only constant extra variables are used.
==================================================
*/