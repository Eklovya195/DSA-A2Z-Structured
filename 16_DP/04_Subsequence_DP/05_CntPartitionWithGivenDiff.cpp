/*
Problem: Count Partitions with Given Difference (DP-18)
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/partitions-with-given-difference/1?utm=codolio"
==================================================
Given an array of N positive integers and an integer D, we need to count the number of ways
to partition the array into two subsets S1 and S2 such that
S1 − S2 = D and S1 ≥ S2.
The order of elements inside subsets does not matter, but each element must belong to exactly
one subset.

Example Explanation
Example 1
Input: arr = [1, 1, 2, 3], D = 1
Total sum = 1 + 1 + 2 + 3 = 7
Let sum of S1 = x and sum of S2 = y
We know:
● x − y = 1
● x + y = 7
Adding both equations:
2x = 8 → x = 4
So the problem becomes:
Count subsets with sum = 4
Valid subsets with sum 4:
● [1, 1, 2]
● [1, 3] (using first 1)
● [1, 3] (using second 1)
So, answer = 3
==================================================
*/

//Recursive Approach
//Same as DP-17 just here sum is (sum+diff)/2
/*
int check(int idx,vector<int>& arr,int target){
        // Base case at index 0 handles all 0s properly
        if(idx==0) {
            if(target==0 && arr[0]==0) return 2;
            if(target==0 || target==arr[0]) return 1;
            return 0;
        }
        //notpick
        int notpick = check(idx-1,arr,target);
        //pick
        int pick = 0;
        if(arr[idx]<=target){
            pick = check(idx-1,arr,target-arr[idx]);
        }
        return pick+notpick;
}

//Time Complexity of this approach is O(2^n) and space Complexity is O(n)
*/

//Approach
/*
1. Let totalSum be the sum of all elements in the array.
2. Let subset sums be S1 and S2.
3. From the problem:
    ○ S1 − S2 = D
    ○ S1 + S2 = totalSum
4. Adding both equations:
    ○ 2 × S1 = totalSum + D
    ○ S1 = (totalSum + D) / 2
5. If (totalSum + D) is odd, partition is impossible → return 0.
6. If D > totalSum, partition is impossible → return 0.
7. Now the problem reduces to:
    ○ Count the number of subsets with sum = target
    ○ where target = (totalSum + D) / 2
    OR target = (totalSum-D)/2 same as (totalSum + D) / 2
8. Use Dynamic Programming to count subsets with given sum.

*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int check(int idx,vector<int>& arr,int target,vector<vector<int>> &dp){
        //Memoization Approach
        // Base case at index 0 handles all 0s properly
        if(idx==0) {
            if(target==0 && arr[0]==0) return 2;
            if(target==0 || target==arr[0]) return 1;
            return 0;
        }
        if(dp[idx][target]!=-1) return dp[idx][target];
        //notpick
        int notpick = check(idx-1,arr,target,dp);
        //pick
        int pick = 0;
        if(arr[idx]<=target){
            pick = check(idx-1,arr,target-arr[idx],dp);
        }
        return dp[idx][target] = pick+notpick;
    }
  
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        //changes from DP-17
        int sum = 0;
        for(int i=0;i<n;i++){
            sum += arr[i];
        }
        if(sum<diff || (sum-diff)%2 != 0) return 0;
        int target = (sum-diff)/2;
        vector<vector<int>> dp(n,vector<int>(target+1,-1));
        return check(n-1,arr,target,dp);
    }
};

int main(){
    vector<int> arr = {5, 2, 6, 4};
    int diff = 3;
    Solution obj;
    cout << obj.countPartitions(arr,diff);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*k)
    There are N*K states, each solved once.
Space Complexity: O(N*k) + O(N)
    DP table plus recursion stack depth.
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
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        //changes from DP-17
        int sum = 0;
        for(int i=0;i<n;i++){
            sum += arr[i];
        }
        if(sum<diff || (sum-diff)%2 != 0) return 0;
        int target = (sum-diff)/2;
        vector<vector<int>> dp(n,vector<int>(target+1,0));
        //base case
        if(arr[0]==0) dp[0][0] = 2;
        else dp[0][0] = 1;
        if(arr[0]!=0 && arr[0]<=target) dp[0][arr[0]] = 1;

        //pick or not pick
        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=target;t++){
                //notpick 
                int notPick = dp[idx-1][t];
                //pick
                int pick = 0;
                if(arr[idx]<=t){
                    pick = dp[idx-1][t-arr[idx]];
                }
                dp[idx][t] = pick+notPick;
            }
        }
        return dp[n-1][target];
    }
};

int main(){
    vector<int> arr = {5, 2, 6, 4};
    int diff = 3;
    Solution obj;
    cout << obj.countPartitions(arr,diff);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*k)
    Two nested loops.
Space Complexity: O(N*k)
    DP table stores results for all cells
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //Tabulation Approach with space optimiazation
    int countPartitions(vector<int>& arr, int diff) {
        int n = arr.size();
        //changes from DP-17
        int sum = 0;
        for(int i=0;i<n;i++){
            sum += arr[i];
        }
        if(sum<diff || (sum-diff)%2 != 0) return 0;
        int target = (sum-diff)/2;
        vector<int> prev(target+1,0);
        vector<int> curr(target+1,0);
        //base case
        if(arr[0]==0) prev[0] = 2;
        else prev[0] = 1;
        if(arr[0]!=0 && arr[0]<=target) prev[arr[0]] = 1;

        //pick or not pick
        for(int idx=1;idx<n;idx++){
            curr[0] = 0;
            for(int t=0;t<=target;t++){
                //notpick 
                int notPick = prev[t];
                //pick
                int pick = 0;
                if(arr[idx]<=t){
                    pick = prev[t-arr[idx]];
                }
                curr[t] = pick+notPick;
            }
            prev = curr;
        }
        return prev[target];
    }
};

int main(){
    vector<int> arr = {5, 2, 6, 4};
    int diff = 3;
    Solution obj;
    cout << obj.countPartitions(arr,diff);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*k)
    Two nested loops.
Space Complexity: O(k)
    Only one row is stored at any time
==================================================
*/
