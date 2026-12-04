/*
Problem: Knapsack with Duplicate Items
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/knapsack-with-duplicate-items4201/1"
==================================================
Problem Statement
A thief wants to rob a store and has a bag with capacity W. The store has n items and each item
is available in infinite quantity.
The weight of items is given in array wt[] and their corresponding values are given in array
val[].
The thief can either take an item completely or not take it at all (no fractions allowed).
An item can be taken any number of times.
We need to find the maximum total value the thief can steal without exceeding the bag
capacity.

Input: val[] = [1, 1], wt[] = [2, 1], capacity = 3
Output: 3
Explanation: The optimal choice is to pick the 2nd element 3 times.
==================================================
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
    f(idx,amount)
Algorithm:
    We solve this using recursion with memoization.
    Define a function f(ind, W) which returns the maximum value we can get using items from
    index 0 to ind with remaining capacity W.
    Base case:
    ● If ind == 0, we only have the first item.
    ● Since items are unlimited, we take it (W / wt[0]) times.
    ● Value = (W / wt[0]) * val[0].
    Choices at index ind:
    ● Not Take: skip current item → f(ind-1, W)
    ● Take: take current item and stay at same index (unbounded)
    → val[ind] + f(ind, W - wt[ind]) (only if wt[ind] <= W)
    We take the maximum of both choices.
    To avoid recomputation, store results in dp[ind][W].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Memoization Approach
    int rec(int idx,vector<int> &wt,vector<int> &val,int W,vector<vector<int>> &dp){
        if(idx==0) {
            if(W>=wt[0]){
                int picktimes = W/wt[0];
                return picktimes*val[0];
            }
            return 0;
        }
        if(dp[idx][W]!=-1) return dp[idx][W];
        //notpick 
        int notpick = 0 + rec(idx-1,wt,val,W,dp);

        //pick
        int pick = 0;
        if(wt[idx]<=W){
            pick = val[idx] + rec(idx,wt,val,W-wt[idx],dp);
        }
        return dp[idx][W] = max(pick,notpick);
      }
  
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<vector<int>> dp(n,vector<int>(capacity+1,-1));
        return rec(n-1,wt,val,capacity,dp);
    }
};

int main(){
    vector<int> val = {1,1};
    vector<int> wt = {2,1};
    int capacity = 3;
    Solution obj;
    cout << obj.knapSack(val,wt,capacity);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * capacity)
    Each state (ind, capacity) is solved once.
Space Complexity: O(N * capacity) + O(N)
    DP table uses N*capacity space and recursion stack uses O(N).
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
    We convert the recursive solution into bottom-up DP.
    Create a DP table:
    dp[ind][cap] = maximum value using items 0..ind with capacity cap.
    Initialization:
    ● For ind = 0, we can take item 0 multiple times:
    dp[0][cap] = (cap / wt[0]) * val[0]
    Transition:
    ● Not Take: dp[ind-1][cap]
    ● Take: val[ind] + dp[ind][cap - wt[ind]] (same row because unlimited)
    Final answer is dp[n-1][W]
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<vector<int>> dp(n,vector<int>(capacity+1,0));
        for(int w=0;w<=capacity;w++){
            if(w>=wt[0]){
                dp[0][w] = (int)(w/wt[0])*val[0];
            }
        }

        for(int idx=1;idx<n;idx++){
            for(int w=0;w<=capacity;w++){
                //notpick 
                int notpick = 0 + dp[idx-1][w];

                //pick
                int pick = 0;
                if(wt[idx]<=w){
                    pick = val[idx] + dp[idx][w-wt[idx]];
                }
                dp[idx][w] = max(pick,notpick);
            }
        }
        return dp[n-1][capacity];
    }
};

int main(){
    vector<int> val = {10, 40, 50, 70};
    vector<int> wt = {1, 3, 4, 5};
    int capacity = 8;
    Solution obj;
    cout << obj.knapSack(val,wt,capacity);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * capacity)
    Two nested loops over items and capacity.
Space Complexity: O(N * capacity)
    DP table of size N * capacity, recursion stack eliminated.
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
  public:
    //Tabulation Approach with space optimization
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<int> prev(capacity+1,0),curr(capacity+1,0);
        for(int w=0;w<=capacity;w++){
            if(w>=wt[0]){
                prev[w] = (int)(w/wt[0])*val[0];
            }
        }

        for(int idx=1;idx<n;idx++){
            for(int w=0;w<=capacity;w++){
                //notpick 
                int notpick = 0 + prev[w];

                //pick
                int pick = 0;
                if(wt[idx]<=w){
                    pick = val[idx] + curr[w-wt[idx]];
                }
                curr[w] = max(pick,notpick);
            }
            prev = curr;
        }
        return prev[capacity];
    }
};

int main(){
    vector<int> val = {10, 40, 50, 70};
    vector<int> wt = {1, 3, 4, 5};
    int capacity = 8;
    Solution obj;
    cout << obj.knapSack(val,wt,capacity);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * capacity)
    Two nested loops over items and capacity.
Space Complexity: O(2*capacity)
    DP table of size capacity, recursion stack eliminated.
==================================================
*/


//Tabulation with space optimization and single array use
//We can reuse the same row because wt and val can be used unlimited times.
//as we are moving left to right we need prev only in case of notPick and 
// that is present in curr in right side and not updated

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach with space optimization with single array
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<int> dp(capacity+1,0);
        for(int w=0;w<=capacity;w++){
            if(w>=wt[0]){
                dp[w] = (int)(w/wt[0])*val[0];
            }
        }

        for(int idx=1;idx<n;idx++){
            for(int w=0;w<=capacity;w++){
                //notpick 
                int notpick = 0 + dp[w];

                //pick
                int pick = 0;
                if(wt[idx]<=w){
                    pick = val[idx] + dp[w-wt[idx]];
                }
                dp[w] = max(pick,notpick);
            }
        }
        return dp[capacity];
    }
};

int main(){
    vector<int> val = {10, 40, 50, 70};
    vector<int> wt = {1, 3, 4, 5};
    int capacity = 8;
    Solution obj;
    cout << obj.knapSack(val,wt,capacity);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N * capacity)
    Two nested loops over items and capacity.
Space Complexity: O(capacity)
    Single DP table of size capacity, recursion stack eliminated.
==================================================
*/