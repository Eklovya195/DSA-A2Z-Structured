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

Dry run example:
nums = [1, 5, 7, 2, 3]
● Start: temp = [1]
● 5 > 1 → temp = [1, 5]
● 7 > 5 → temp = [1, 5, 7]
● 2 ≤ 7 → replace 5 → temp = [1, 2, 7]
● 3 ≤ 7 → replace 7 → temp = [1, 2, 3]
Length of temp = 3, which is the LIS length.
Binary search helps keep temp minimal, allowing better chances to build longer subsequences later.
==================================================
*/

/*
Algorithm:
    We solve this problem using a greedy approach combined with binary search.
    We maintain a temporary array temp.
    temp does not store the actual LIS, but it stores the smallest possible ending value of an increasing subsequence of a given length.
    Steps:
    1. Initialize an empty array temp.
    2. Insert the first element of nums into temp.
    3. Traverse the array from the second element onward:
        ○ If the current element is greater than the last element of temp, append it to temp.
        ○ Otherwise, find the index of the smallest element in temp that is greater than or
        equal to the current element using binary search (lower_bound), and replace that element.
    4. At the end, the size of temp gives the length of the LIS

Note : temp might not store correct LIS but it always store correct length of LIS
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        //LIS using Binary Search (Onlogn)
        vector<int> temp;
        int len = 1;
        temp.push_back(nums[0]);
        for(int i=1;i<n;i++){
            if(nums[i]>temp.back()){
                temp.push_back(nums[i]);
                len++;
            }else{
                //here this lower_bound uses binary search and give the 
                //smallest index that has value equal to nums[i] or just greater than nums[i]
                int idx = lower_bound(temp.begin(),temp.end(),nums[i]) - temp.begin();
                temp[idx] = nums[i];
            }
        }
        return len;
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
Time Complexity: O(N log N)
    For each element, we perform a binary search on the temp array, which takes log N time.
Space Complexity: O(N)
    The temp array can grow up to size N in the worst case.
==================================================
*/