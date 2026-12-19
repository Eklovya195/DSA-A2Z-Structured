/*
Problem: 368. Largest Divisible Subset
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/largest-divisible-subset/description/?utm=codolio"
==================================================
We are given an array nums of positive integers.
We need to find the largest subset such that for every pair (a, b) in the subset, either a % b == 0
or b % a == 0 holds true.
If multiple valid subsets exist, we can return any one of them.

Input: nums = [1,2,4,8]
Output: [1,2,4,8]
==================================================
*/

// Note:- This question is exact similar to Printing LIS
// just here in place of increasing we need divisibility condition
// so just (nums[i]%nums[j]==0) consdition changed and 
// we need to sort the array first as here subset is asked not subsequence so order not matter here
//Contructive Algorithm Method
/*
Algorithm:
    We solve this problem using Dynamic Programming with reconstruction.
    1. First, sort the array in ascending order.
    This helps because if nums[i] is divisible by nums[j] and i > j, then nums[i] can extend the
    divisible subset ending at j.
    2. Create two arrays:
    ○ dp[i]: length of the longest divisible subset ending at index i.
    ○ parent[i]: previous index used to form the subset ending at i.
    3. Initialize:
    ○ dp[i] = 1 for all i, since each element alone is a valid subset.
    ○ parent[i] = i initially.
    4. For each index i, check all previous indices prevInd < i:
    ○ If nums[i] % nums[prevInd] == 0 and dp[prevInd] + 1 > dp[i],
    update dp[i] and set parent[i] = prevInd.
    5. While filling dp, keep track of the index where the maximum subset length ends
    (lastIndex).
    6. Backtrack from lastIndex using the parent array to collect the elements of the subset.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        int n = nums.size();
        //for subset order doesn't matter
        sort(nums.begin(),nums.end());

        vector<int> dp(n,1),prev(n,0);
        int maxi = 1;
        int lastidx = 0;
        for(int i=1;i<n;i++){
            prev[i] = i;
            for(int j=0;j<i;j++){
                if(nums[i]%nums[j]==0 && 1+dp[j]>dp[i]){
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
        while(prev[lastidx]!=lastidx){
            lastidx = prev[lastidx];
            lis.push_back(nums[lastidx]);
        }
        return lis;   
    }
};

int main(){
    vector<int> nums = {10,20,3,40};
    Solution obj;
    vector<int> ans = obj.largestDivisibleSubset(nums);
    for(const auto &it:ans){
        cout << it << " ";
    }
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    We use two nested loops to fill the dp and parent arrays.
Space Complexity: O(n)
    We use dp and parent arrays of size n to store subset length and reconstruction path.
==================================================
*/