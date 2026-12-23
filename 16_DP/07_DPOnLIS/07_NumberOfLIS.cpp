/*
Problem: 673. Number of Longest Increasing Subsequence
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/number-of-longest-increasing-subsequence/description/?utm=codolio"
==================================================
We are given an integer array nums.
Our task is to find how many Longest Increasing Subsequences (LIS) exist in the array.
A Longest Increasing Subsequence is a subsequence where:
● Elements are strictly increasing.
● The length of the subsequence is maximum possible.

Input: nums = [1,3,5,4,7]
Output: 2
Explanation: The two longest increasing subsequences are [1, 3, 4, 7] and [1, 3, 5, 7].
==================================================
*/

/*
Algorithm:
    In the normal LIS problem, we only track the length of LIS ending at each index.
    Here, we also need to count how many such LIS end at each index.
    Steps:
    1. Create two arrays:
        ○ dp[i]: length of LIS ending at index i.
        ○ cnt[i]: number of LIS of length dp[i] ending at index i.
    2. Initialize:
        ○ dp[i] = 1 for all i, because each element alone forms an LIS of length 1.
        ○ cnt[i] = 1 for all i, because there is one such subsequence.
    3. For each index i, check all previous indices j < i:
        ○ If nums[j] < nums[i] and dp[j] + 1 > dp[i]:
            ■ Update dp[i] = dp[j] + 1.
            ■ Set cnt[i] = cnt[j] because we found a longer LIS.
        ○ Else if nums[j] < nums[i] and dp[j] + 1 == dp[i]:
            ■ Add cnt[j] to cnt[i], because another LIS of same length is found.
    4. Keep track of the maximum LIS length found.
    5. At the end, sum cnt[i] for all indices where dp[i] equals the maximum length
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();
        //Constructive Algorithm
        vector<int> dp(n,1),cnt(n,1);
        int maxi = 1;
        for(int i=1;i<n;i++){
            for(int j=0;j<i;j++){
                if(nums[j]<nums[i] && 1+dp[j]>dp[i]){
                    dp[i] = 1+dp[j];
                    cnt[i] = cnt[j];
                }else if(nums[j]<nums[i] && 1+dp[j]==dp[i]){
                    cnt[i] += cnt[j];
                }
            }
            maxi = max(maxi,dp[i]);
        }
        int ans = 0;
        //cnt all LIS(having dp[i] value as maxi)
        for(int i=0;i<n;i++){
            if(dp[i]==maxi){   //means maximum length LIS
                ans += cnt[i];
            }
        }
        return ans;
    }
};

int main(){
    vector<int> nums = {2,2,2,2,2};
    Solution obj;
    cout << obj.findNumberOfLIS(nums);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    For each element, we compare it with all previous elements.
Space Complexity: O(n)
    We use two arrays of size N to store LIS length and count
==================================================
*/