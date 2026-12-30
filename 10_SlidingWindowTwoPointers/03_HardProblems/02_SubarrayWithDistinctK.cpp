/*
Problem: 992. Subarrays with K Different Integers
Difficulty: Hard
Video Link : "https://youtu.be/uJJSGxfzix8"
Practice Link: "https://leetcode.com/problems/subarrays-with-k-different-integers/submissions/2228049963/?utm=codolio"
==================================================
Given an integer array nums and an integer k, return the number of good subarrays of nums.
A good array is an array where the number of different integers in that array is exactly k.
A subarray is a contiguous part of an array.

Input: nums = [1,2,1,2,3], k = 2
Output: 7
Explanation: Subarrays formed with exactly 2 different integers: [1,2], [2,1], [1,2], [2,3], [1,2,1], [2,1,2], [1,2,1,2]
==================================================
*/


//One Line approach
// Count subarrays with at most k distinct elements and subtract the count of subarrays with at most k - 1 distinct elements to isolate those with exactly k.

//Approach 1: 2 pass solution
/*
==================================================
Approach:
    1. Create a Helper Function (slidingWindow(nums, k)):
        • Goal: Count all contiguous subarrays that contain at most k distinct elements.
        • Initialize: Set two pointers i = 0 (left) and j = 0 (right), a hash map mp to store element frequencies, and cnt = 0.
        • Expand Window: Move j from 0 to n - 1 and add nums[j] to the frequency map.
        • Shrink Window: If mp.size() > k (too many distinct elements), decrement the count of nums[i], remove it from mp if its count hits 0, and increment i until mp.size() <= k.
        • Count Subarrays: Add (j - i + 1) to cnt. (Why? Because if the window [i...j] is valid, every smaller subarray ending at j—starting from i, i+1, ..., up to j—is also valid)
    2. Calculate Final Answer (subarraysWithKDistinct):
        • Call slidingWindow(nums, k) to get subarrays with <= k distinct elements.
        • Call slidingWindow(nums, k - 1) to get subarrays with <= k - 1 distinct elements.
        • Subtract the two results: Count(≤ k) - Count(≤ k - 1) = Count(= k)
==================================================
*/

//Note :- to find all subarray with <=k distinct element ending at j = j-i+1
/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int slidingWindow(vector<int>& nums,int k){
        unordered_map<int,int> mp;
        int n = nums.size();
        int i = 0;
        int j = 0;
        int cnt = 0;
        while(j<n){
            mp[nums[j]]++;
            while(mp.size()>k){
                mp[nums[i]]--; //shrink the window
                if(mp[nums[i]]==0){
                    mp.erase(nums[i]);
                }
                i++;
            }
            //give all subarray ending at j with <=k distinct elements
            cnt += (j-i+1); 
            j++;
        }
        return cnt;
    }

    int subarraysWithKDistinct(vector<int>& nums, int k) {
        //cnt elements ending at j with <=k elements subtract(-) <=k-1 elements
        return slidingWindow(nums,k)-slidingWindow(nums,k-1);
    }
};

int main(){
    vector<int> nums = {1,2,1,2,3};
    int k = 2;
    Solution obj;
    cout << obj.subarraysWithKDistinct(nums,k);
    return 0;
}
*/


/*
==================================================
• Time Complexity: O(N)
	• The slidingWindow function runs twice.
	• Inside slidingWindow, the right pointer j moves across the array once (N steps), and the left pointer i also moves forward at most N times total across the entire loop. 
    Hash map insertions, lookups, and deletions take O(1) on average. Thus, 2 × O(2N) = O(N).
• Space Complexity: O(K) (or O(N) in the worst case)
	• The hash map stores at most k + 1 distinct elements at any given time before shrinking. If k ≈ N, it takes O(N) space.
==================================================
*/

//Approach 2 : One pass solution
/*
==================================================
Approach:
    1. Initialize: Track window boundaries i_max = 0 (furthest valid left), i = 0 (nearest valid left), j = 0 (right), frequency map mp, and cnt = 0.
    2. Expand: Add nums[j] to mp.
    3. Fix Invalid Window (mp.size() > k): Shrink from i, remove zero-frequency elements, and reset i_max = i.
    4. Minimize Window (mp[nums[i]] > 1): Drop duplicate elements from the left (i++) until nums[i] appears only once, marking the smallest valid window [i...j].
    5. Count: If mp.size() == k, add (i - i_max + 1) to cnt (all valid subarrays ending at j start between i_max and i).
    6. Repeat: Increment j until the end of the array and return cnt
==================================================
*/
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        unordered_map<int,int> mp;
        int n = nums.size();
        int i = 0;
        int j = 0;
        int i_max = 0;
        int cnt = 0;
        while(j<n){
            mp[nums[j]]++;

            //handle invalid array
            while(mp.size()>k){
                mp[nums[i]]--; //shrink the window
                if(mp[nums[i]]==0){
                    mp.erase(nums[i]);
                }
                i++;
                i_max = i;
            }

            //find the smallest subarray by reducing the freq of nums[i]
            while(mp[nums[i]]>1){
                mp[nums[i]]--;
                i++;
            }

            if(mp.size()==k){
                cnt += (i-i_max+1);
            }
            j++;
        }
        return cnt; 
    }
};

int main(){
    vector<int> nums = {1,2,1,2,3};
    int k = 2;
    Solution obj;
    cout << obj.subarraysWithKDistinct(nums,k);
    return 0;
}

/*
==================================================
• Time Complexity: O(3*N)
• Space Complexity: O(K) (or O(N) in the worst case)
	• The hash map stores at most k + 1 distinct elements at any given time before shrinking. If k ≈ N, it takes O(N) space.
==================================================
*/