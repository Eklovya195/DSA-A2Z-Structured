/*
Problem: Longest Bitonic Subsequence
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/longest-bitonic-subsequence0824/1?utm=codolio"
==================================================
We are given an array arr of size n.
We need to find the length of the longest bitonic subsequence.
A bitonic subsequence is a sequence that:
● First strictly increases
● Then strictly decreases
The elements do not need to be contiguous, but their order must be preserved

Input: arr[] = [1, 2, 5, 3, 2]
Output: 5
Explanation: The sequence [1, 2, 5] is increasing and the sequence [3, 2] is decreasing so merging both we will get length 5.
==================================================
*/

//This will give TLE in GFG beacuse there is a need of solution nlogn
/*
Algorithm:
    We solve this problem using Dynamic Programming by combining two sequences.
    1. Longest Increasing Subsequence (LIS)
    For every index i, compute the length of the longest increasing subsequence ending at i.
        ○ Initialize LIS_dp[i] = 1 for all i.
        ○ For each i, check all previous indices prev < i.
        ○ If arr[prev] < arr[i], update LIS_dp[i] = max(LIS_dp[i], LIS_dp[prev] + 1).
    2. Longest Decreasing Subsequence (LDS)
    For every index i, compute the length of the longest decreasing subsequence starting at i.
        ○ Initialize LDS_dp[i] = 1 for all i.
        ○ Traverse from right to left.
        ○ For each i, check all next indices prev > i.
        ○ If arr[prev] < arr[i], update LDS_dp[i] = max(LDS_dp[i], LDS_dp[prev] + 1).
    3. Combine LIS and LDS
        For each index i, the length of the bitonic subsequence with peak at i is:
        LIS_dp[i] + LDS_dp[i] - 1
        We subtract 1 because arr[i] is counted twice.
    4. Track the maximum value obtained from all indices.
*/

/*

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int longestBitonic(vector<int> &arr) {
        int n = arr.size();
        
        vector<int> LIS(n,1),LDS(n,1);
        
        //calculating Longest Increasing Subsequence for each index
        for(int idx=0;idx<n;idx++){
            for(int prevIdx=0;prevIdx<idx;prevIdx++){
                if(arr[prevIdx]<arr[idx] && LIS[idx]<LIS[prevIdx]+1){
                    LIS[idx] = LIS[prevIdx]+1;
                }
            }
        }
        
        //calculating Longest Decreasing Subsequence for each index
        for(int idx=n-1;idx>=0;idx--){
            for(int prevIdx=n-1;prevIdx>idx;prevIdx--){
                if(arr[prevIdx]<arr[idx] && LDS[idx]<LDS[prevIdx]+1){
                    LDS[idx] = LDS[prevIdx]+1;
                }
            }
        }
        
        //calculating ans = LIS[idx]+LDS[idx]-1 (-1 because of double calculating idx)
        int ans = 0;
        for(int idx=0;idx<n;idx++){
            if (LIS[idx] > 1 && LDS[idx] > 1) {
               int val = LIS[idx] + LDS[idx] - 1;
               ans = max(ans, val);
           }
        }
        return ans;
    }
};

int main(){
    vector<int> nums = {1, 11, 2, 10, 4, 5, 2, 1};
    Solution obj;
    cout << obj.longestBitonic(nums);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n²)
    We use two nested loops to compute LIS and LDS.
Space Complexity: O(n)
    We use two arrays of size n to store LIS and LDS values.
==================================================
*/

//Optimal Solution
//O(nlogn) solution means using binary search method 
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int longestBitonic(vector<int> &arr) {
        int n = arr.size();
        
        vector<int> LIS(n,1),LDS(n,1);
        vector<int> temp;
        
        //calculating Longest Increasing Subsequence for each index
        //using binary search (nlogn)
        for(int idx=0;idx<n;idx++){
            //push 
            if(temp.empty() || temp.back()<arr[idx]){
                temp.push_back(arr[idx]);
                LIS[idx] = temp.size();
            }else{
                //find out index with value greater than arr[idx]
                int index = lower_bound(temp.begin(),temp.end(),arr[idx])-temp.begin();
                temp[index] = arr[idx];
                //update with updated index
                LIS[idx] = index+1;
            }
        }
        
        vector<int> temp2;
        //calculating Longest Decreasing Subsequence for each index
        //using binary search (nlogn)
        for(int idx=n-1;idx>=0;idx--){
            //push 
            if(temp2.empty() || temp2.back()<arr[idx]){
                temp2.push_back(arr[idx]);
                LDS[idx] = temp2.size();
            }else{
                //find out index with value greater than arr[idx]
                int index = lower_bound(temp2.begin(),temp2.end(),arr[idx])-temp2.begin();
                temp2[index] = arr[idx];
                //update with updated index
                LDS[idx] = index+1;
            }
        }
        
        //calculating ans = LIS[idx]+LDS[idx]-1 (-1 because of double calculating idx)
        int ans = 0;
        for(int idx=0;idx<n;idx++){
            if (LIS[idx] > 1 && LDS[idx] > 1) {
               int val = LIS[idx] + LDS[idx] - 1;
               ans = max(ans, val);
           }
        }
        return ans;
    }
};

int main(){
    vector<int> nums = {1, 11, 2, 10, 4, 5, 2, 1};
    Solution obj;
    cout << obj.longestBitonic(nums);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(nlogn)
Space Complexity: O(n)
    We use two arrays of size n to store LIS and LDS values.
==================================================
*/