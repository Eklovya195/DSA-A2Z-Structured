/*
Problem: 300. Longest Increasing Subsequence
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/longest-increasing-subsequence/description/?utm=codolio"
==================================================
We are given an integer array nums.
We need to find the length of the longest subsequence such that the elements are in strictly
increasing order.
A subsequence is formed by deleting some elements without changing the order of the
remaining elements.

Input: nums = [10,9,2,5,3,7,101,18]
Output: 4
Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
==================================================
*/

//Memoization Approach
/*
Algorithm:
    We use recursion with memoization to try all possible subsequences.
    We define a function that works with two variables:
        ● ind: current index we are at
        ● prev_ind: index of the previously taken element in the subsequence
    If no element has been taken yet, prev_ind = -1.
    At every index, we have two choices:
    ● Do not take the current element and move to the next index.
    ● Take the current element if it is strictly greater than the previously taken element.
    To store overlapping subproblems, we use a 2D DP array:
    ● dp[ind][prev_ind + 1]
    We add 1 to prev_ind because prev_ind can be -1, and array indices cannot be negative.
    Base case:
    ● If we are out of bound, return 0.
    The answer is the maximum length obtained by either taking or not taking the current element.
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rec(int idx,vector<int> &nums,int prevIdx,vector<vector<int>> &dp){
        //base case
        if(idx==nums.size()){
            return 0;
        }

        if(dp[idx][prevIdx+1] != -1) return dp[idx][prevIdx+1];
        int notPick = rec(idx+1,nums,prevIdx,dp);
        int pick = 0;
        if(prevIdx == -1 || nums[idx] > nums[prevIdx]){
            pick = 1 + rec(idx+1,nums,idx,dp);
        }
        return dp[idx][prevIdx+1] = max(pick,notPick);
    }

    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        //Memoization Approach from 0 to n
        vector<vector<int>> dp(n,vector<int>(n+1,-1));
        return rec(0,nums,-1,dp);
    }
};

int main(){
    vector<int> nums = {10,9,2,5,3,7,101,18};
    Solution obj;
    cout << obj.lengthOfLIS(nums);
    return 0;
}

*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    There are n possible values for ind and n possible values for prev_ind. Each state is computed once.
Space Complexity: O(n²) + O(n)
    We use a 2D DP array of size n × (n+1).
    The recursion stack can go up to O(n), but it is dominated by the DP array.
==================================================
*/



//Tabulation Approach (bottom-up)
/*
Algorithm:
    We use bottom-up tabulation to find the longest increasing subsequence.
    Create a 2D DP table dp[n + 1][n + 1] initialized to 0 (handles the base case when idx == n).
    Use two indices shifted by +1 on the second dimension so prevIdx = -1 maps to column 0:
        • idx: current index, looping from n - 1 down to 0
        • prevIdx: previous taken index, looping from idx - 1 down to -1
    At each state, evaluate two choices:
        • Skip: notPick = dp[idx + 1][prevIdx + 1]
        • Take (if prevIdx == -1 or nums[idx] > nums[prevIdx]): pick = 1 + dp[idx + 1][idx + 1]
    Store dp[idx][prevIdx + 1] = max(pick, notPick).
    Return dp[0][0].
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(n+1,0));
        for(int idx=n-1;idx>=0;idx--){
            for(int prevIdx=idx-1;prevIdx>=-1;prevIdx--){
                int notPick = dp[idx+1][prevIdx+1];
                int pick = 0;
                if(prevIdx == -1 || nums[idx] > nums[prevIdx]){
                    pick = 1 + dp[idx+1][idx+1];
                }
                dp[idx][prevIdx+1] = max(pick,notPick);
            }
        }
        return dp[0][0];
    }
};

int main(){
    vector<int> nums = {10,9,2,5,3,7,101,18};
    Solution obj;
    cout << obj.lengthOfLIS(nums);
    return 0;
}

*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    There are n possible values for ind and n possible values for prev_ind. Each state is computed once.
Space Complexity: O(n²) 
    We use a 2D DP array of size n × (n+1).
==================================================
*/

//Tabulation Approach with space optimization
/*
Algorithm:
    We use space-optimized tabulation with two 1D arrays, prev and curr, of size n + 1 initialized to 0 (prev stores results for idx + 1).
    Shift prevIdx by +1 so prevIdx = -1 maps to index 0:
    • idx: current index, looping from n - 1 down to 0
    • prevIdx: previous taken index, looping from idx - 1 down to -1
    At each state, evaluate two choices:
    • Skip: notPick = prev[prevIdx + 1]
    • Take (if prevIdx == -1 or nums[idx] > nums[prevIdx]): pick = 1 + prev[idx + 1]
    Store curr[prevIdx + 1] = max(pick, notPick), then copy prev = curr after each idx.
    Return prev[0].
*/
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        //Tabulation Approach with space optimization
        vector<int> prev(n+1,0),curr(n+1,0);
        for(int idx=n-1;idx>=0;idx--){
            for(int prevIdx=idx-1;prevIdx>=-1;prevIdx--){
                int notPick = prev[prevIdx+1];
                int pick = 0;
                if(prevIdx == -1 || nums[idx] > nums[prevIdx]){
                    pick = 1 + prev[idx+1];
                }
                curr[prevIdx+1] = max(pick,notPick);
            }
            prev = curr;
        }
        return prev[0];
    }
};

int main(){
    vector<int> nums = {10,9,2,5,3,7,101,18};
    Solution obj;
    cout << obj.lengthOfLIS(nums);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    There are n possible values for ind and n possible values for prev_ind. Each state is computed once.
Space Complexity: O(2*n)
    We use a 2 1D DP array of size (n+1).
==================================================
*/

//Contructive Algorithm Method
/*
Core idea: Instead of tracking (idx, prevIdx), 
define dp[i] as the length of the longest strictly increasing subsequence that ends at index i.
Algorithm:
    • State & base case: Create dp of size n filled with 1, because every element alone is a valid subsequence of length 1. 
    • Set maxi = 1.
    • Current element (i from 1 to n - 1): Try attaching nums[i] to the end of every earlier subsequence.
    • Earlier element (j from 0 to i - 1): If nums[j] < nums[i], then nums[i] can extend the best subsequence ending at j, giving length 1 + dp[j]. Update dp[i] = max(dp[i], 1 + dp[j]).
    • Global answer: Because the longest subsequence can end at any index (not necessarily n - 1), update maxi = max(maxi, dp[i]) after each i, then return maxi.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        //Constructive Algorithm
        vector<int> dp(n,1);
        int maxi = 1;
        for(int i=1;i<n;i++){
            for(int j=0;j<i;j++){
                if(nums[j]<nums[i]){
                    dp[i] = max(1+dp[j],dp[i]);
                }
            }
            maxi = max(maxi,dp[i]);
        }
        return maxi;
    }
};

int main(){
    vector<int> nums = {10,9,2,5,3,7,101,18};
    Solution obj;
    cout << obj.lengthOfLIS(nums);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
Space Complexity: O(n)
==================================================
*/