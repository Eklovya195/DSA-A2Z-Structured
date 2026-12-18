/*
Problem: Get Longest Increasing Subsequence
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/printing-longest-increasing-subsequence/1?utm=codolio"
==================================================
We are given an array arr of size n.
Our task is to return the Longest Increasing Subsequence (LIS) such that:
● The subsequence is strictly increasing.
If multiple LIS are possible, we return the one that is index-wise lexicographically
smallest, meaning the elements are chosen as early as possible from the original array.
A subsequence is formed by deleting elements without changing the order.

Input: arr[] = [10, 20, 3, 40]
Output: [10, 20, 40]
Explanation: [10, 20, 40] is the longest subsequence where each number is greater than the previous one, maintaining the original order.
==================================================
*/

//Contructive Algorithm Method
/*
Algorithm:
    We use Dynamic Programming to first compute the length of LIS ending at each index.
    Steps:
    1. Create a DP array dp[] where dp[i] stores the length of LIS ending at index i.
    2. Create another array prev[] to store the previous index of the element used in LIS for reconstruction.
    3. Initialize dp[i] = 1 for all i because every element alone is an LIS of length 1.
    4. For every index i, check all previous indices j < i:
        ○ If arr[j] < arr[i] and dp[j] + 1 > dp[i], update dp[i] and set prev[i] = j.
        ○ This ensures we always pick the earliest valid sequence, giving lexicographically smallest LIS.
    5. Find the index with the maximum value in dp[].
    6. Reconstruct the LIS by following prev[] pointers backward.
    7. Reverse the collected sequence to get the correct LIS order.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> getLIS(vector<int>& nums) {
        int n = nums.size();
        //Constructive Algorithm
        vector<int> dp(n,1),prev(n);
        prev[0] = 0;
        int maxi = 1;
        int lastidx = 0;
        for(int i=1;i<n;i++){
            prev[i] = i;
            for(int j=0;j<i;j++){
                if(nums[j]<nums[i] && 1+dp[j]>dp[i]){
                    dp[i] = 1+dp[j];
                    prev[i] = j;
                }
            }
            if(dp[i]>maxi){
                maxi = dp[i];
                lastidx = i;
            }
        }

        //here backtrack method is used to store answer in reverse order
        vector<int> lis;
        lis.push_back(nums[lastidx]);
        int i = 1;
        while(prev[lastidx]!=lastidx){
            lastidx = prev[lastidx];
            lis.push_back(nums[lastidx]);
        }
        reverse(lis.begin(),lis.end());
        return lis;
    }
};

int main(){
    vector<int> nums = {10,20,3,40};
    Solution obj;
    vector<int> ans = obj.getLIS(nums);
    for(const auto &it:ans){
        cout << it << " ";
    }
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
Space Complexity: O(n)
==================================================
*/