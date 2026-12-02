/*
Problem: 494. Target Sum
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/target-sum/description/?utm=codolio"
==================================================
We are given an array ARR of size N and an integer Target. We must place either a + or - sign
in front of every element of the array. After placing signs in front of all elements, we add them
together. Our task is to count the total number of different ways in which the final sum becomes
exactly equal to Target.

Input: nums = [1,1,1,1,1], target = 3
Output: 5
Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
-1 + 1 + 1 + 1 + 1 = 3
+1 - 1 + 1 + 1 + 1 = 3
+1 + 1 - 1 + 1 + 1 = 3
+1 + 1 + 1 - 1 + 1 = 3
+1 + 1 + 1 + 1 - 1 = 3
==================================================
*/

//Without Thinking about this problem as s1-s2=d problem 
//Memoization approach is 
/*
class Solution {
public:
    int rec(int idx,vector<int> &nums,int totalsum,int target,int sum,vector<vector<int>> &dp){
        //base case
        if(idx<0){
            return sum==target;
        }
        if(dp[idx][sum+totalsum]!=-1) return dp[idx][sum+totalsum];
        //add
        int add = rec(idx-1,nums,totalsum,target,sum+nums[idx],dp);
        //subtract
        int sub = rec(idx-1,nums,totalsum,target,sum-nums[idx],dp);
        return dp[idx][sum+totalsum] = add + sub;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int totalsum = 0;
        for(int i=0;i<n;i++){
            totalsum += nums[i];
        }
        vector<vector<int>> dp(n,vector<int>(2*totalsum+1,-1));
        return rec(n-1,nums,totalsum,target,0,dp);
    }
};
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
    f(idx,target)
Algorithm:
    Trying all + and - combinations directly is exponential. Instead, we reduce the problem to a known DP problem.
    Let:
    ● totSum = sum of all array elements
    ● Elements with + sign form subset S1
    ● Elements with - sign form subset S2
    We know:
    S1 - S2 = target
    S1 + S2 = totSum
    Solving these equations:
    S2 = (totSum - target) / 2
    So the problem becomes:
    Count number of subsets whose sum is (totSum - target) / 2
    Edge cases:
    ● If totSum < target, answer is 0
    ● If (totSum - target) is odd, answer is 0
    Now we count subsets with given sum using recursion + memoization.
    Recursive definition f(ind, target):
    ● Number of ways to form target using elements from index 0 to ind.
    Base cases:
    ● If ind == 0:
        ○ If target == 0 and arr[0] == 0, return 2 (pick or not pick)
        ○ If target == 0 or target == arr[0], return 1
        ○ Else return 0
    Choices:
    ● Not pick current element → f(ind-1, target)
    ● Pick current element (if possible) → f(ind-1, target - arr[ind])
    Store results in dp[ind][target].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rec(int idx,vector<int> &nums,int tar,vector<vector<int>> &dp){
        //base case
        if(idx==0){
            if(nums[0]==0 && tar==0) return 2;
            if(tar==0 || tar==nums[0]) return 1;
            return 0;
        }
        if(dp[idx][tar]!=-1) return dp[idx][tar];
        //pick
        int pick = 0;
        if(nums[idx]<=tar){
            pick = rec(idx-1,nums,tar-nums[idx],dp);
        }
        //notpick
        int notPick = rec(idx-1,nums,tar,dp);
        return dp[idx][tar] = pick + notPick;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int totalsum = 0;
        int tar = 0;
        for(int i=0;i<n;i++){
            totalsum += nums[i];
        }
        if(totalsum<target || (totalsum-target)%2!=0) return 0;
        else tar = (totalsum-target)/2;
        vector<vector<int>> dp(n,vector<int>(tar+1,-1));
        return rec(n-1,nums,tar,dp);
    }
};

int main(){
    vector<int> nums = {1,1,1,1,1};
    int target = 3;
    Solution obj;
    cout << obj.findTargetSumWays(nums,target);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*tar)
    There are N*tar states and each is computed once.
Space Complexity: O(N*tar) + O(N)
    N*tar for DP table and O(N) recursion stack.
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
    We convert the memoization solution into bottom-up DP.
    Let newTarget = (totalSum - target) / 2.
    Create a DP table:
    dp[i][j] = number of ways to form sum j using first i elements.
    Initialization:
    ● dp[i][0] = 1 for all i (empty subset gives sum 0)
    Transition:
    ● Not pick: dp[i-1][j]
    ● Pick (if possible): dp[i-1][j - nums[i-1]]
    Final answer: dp[n][newTarget].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Appraoch
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int totalsum = 0;
        int tar = 0;
        for(int i=0;i<n;i++){
            totalsum += nums[i];
        }
        if(totalsum<target || (totalsum-target)%2!=0) return 0;
        else tar = (totalsum-target)/2;
        vector<vector<int>> dp(n,vector<int>(tar+1,0));
        //base case
        if(nums[0]==0) dp[0][0] = 2;
        else dp[0][0] = 1;
        if(nums[0]!=0 && nums[0]<=tar) dp[0][nums[0]] = 1;

        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=tar;t++){
                int notPick = dp[idx-1][t];

                int pick = 0;
                if(nums[idx]<=t){
                    pick = dp[idx-1][t-nums[idx]];
                }
                dp[idx][t] = pick+notPick;
            }
        }
        return dp[n-1][tar];
    }
};

int main(){
    vector<int> nums = {1,1,1,1,1};
    int target = 3;
    Solution obj;
    cout << obj.findTargetSumWays(nums,target);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*tar)
    There are N*tar states and each is computed once.
Space Complexity: O(N*tar)
    N*tar for DP table.
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Appraoch with space optimization
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int totalsum = 0;
        int tar = 0;
        for(int i=0;i<n;i++){
            totalsum += nums[i];
        }
        if(totalsum<target || (totalsum-target)%2!=0) return 0;
        else tar = (totalsum-target)/2;
        vector<int> prev(tar+1,0),curr(tar+1,0);
        //base case
        if(nums[0]==0) prev[0] = 2;
        else prev[0] = 1;
        if(nums[0]!=0 && nums[0]<=tar) prev[nums[0]] = 1;

        for(int idx=1;idx<n;idx++){
            for(int t=0;t<=tar;t++){
                int notPick = prev[t];

                int pick = 0;
                if(nums[idx]<=t){
                    pick = prev[t-nums[idx]];
                }
                curr[t] = pick+notPick;
            }
            prev = curr;
        }
        return prev[tar];
    }
};

int main(){
    vector<int> nums = {1,1,1,1,1};
    int target = 3;
    Solution obj;
    cout << obj.findTargetSumWays(nums,target);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N*tar)
    There are N*tar states and each is computed once.
Space Complexity: O(2*tar)
==================================================
*/

