/*
Problem: Count Subsets with Sum K (DP-17)
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://takeuforward.org/practice/dsa/count-all-subsequences-with-sum-k?utm=codolio"
==================================================
We are given an array arr of n integers and an integer K.
We need to count the number of subsets whose sum is exactly K.
A subset can be non-contiguous, but elements must follow the original order

Input : nums = [4, 9, 2, 5, 1] , k = 10
Output : 2
Explanation : The possible subsets with sum k are [9, 1] , [4, 5, 1].
==================================================
*/

//Recursive Approach
// For every element, we have two choices:
// 1. Include the element → reduce target by arr[i]
// 2. Exclude the element → target remains the same
// This naturally leads to a pick / not-pick DP pattern


// Base case at index 0 handles all 0s properly
// if(idx==0) {
//             if(target==0 && arr[0]==0) return 2;
//             if(target==0 || target==arr[0]) return 1;
//             return 0;
//  }
/*
class Solution{
    // #define ll long long
    public:  
    void funcGenerate(int idx,vector<int>& nums,int k,int n,int &cnt,int sum){
        if(idx == n){
            if(sum == k){
                cnt++;
            }
            return;
        }
        //picked one
        sum += nums[idx];

        funcGenerate(idx+1,nums,k,n,cnt,sum);

        sum -= nums[idx];

        //not picked
        funcGenerate(idx+1,nums,k,n,cnt,sum);
    }  	
    int countSubsequenceWithTargetSum(vector<int>& nums, int k){
        int n = nums.size();
        int idx = 0;
        int cnt = 0;
        int sum = 0;
        funcGenerate(idx,nums,k,n,cnt,sum);
        return cnt;
    }
};

//Time Complexity of this approach is O(2^n) and space Complexity is O(n)
*/

//Memoization Approach (We think about Memoization beause of overlapping sub problems)
/*
Algorithm:
    ● Define dp[ind][target] = number of subsets using elements 0..ind with sum = ktarget
    Recursive relation:
    notPick -> dp[ind][target] = dp[ind+1][target] // not pick
    pick ->  dp[ind][target] = dp[ind+1][target-nums[ind]] // pick (if arr[ind] <= target)
    ●Base Cases
    ● If sum>k → return 0 (sum goes larger than needed k)
    ● If ind == nums.size():
        ○ return 1 if sum == k
        ○ else 0
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution{
    public:  
    int funcGenerate(int idx,vector<int>& nums,int k,int sum,vector<vector<int>> &dp){
        if(sum > k) return 0;
        if(idx == nums.size()){
            return (sum==k)?1:0;
        }

        if(dp[idx][sum]!=-1) return dp[idx][sum];
        //pick
        int pick = 0;
        if(nums[idx]<=k-sum){
            pick = funcGenerate(idx+1,nums,k,sum+nums[idx],dp);
        }
        //not picked
        int notPick = funcGenerate(idx+1,nums,k,sum,dp);
        return dp[idx][sum] = pick+notPick;
    }  	
    int countSubsequenceWithTargetSum(vector<int>& nums, int k){
        int n = nums.size();
        int idx = 0;
        int sum = 0;
        vector<vector<int>> dp(n,vector<int>(k+1,-1));
        return funcGenerate(idx,nums,k,sum,dp);
    }
};

int main(){
    vector<int> arr = {4, 9, 2, 5, 1};
    int k = 10;
    Solution obj;
    cout << obj.countSubsequenceWithTargetSum(arr,k);
    return 0;
}
*/


//Befor Memoization time complexity was 2^(n*n) because of recursion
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
Algorithm:
    ● dp[i][t] = number of subsets using elements 0..i with sum t
    ● Initialize:
        ○ dp[i][0] = 1 for all i
        ○ dp[0][arr[0]] = 1 (if arr[0] <= K)
    ● Fill table using the same include / exclude logic
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution{
    public:  
    //Tabulation Approach
    int countSubsequenceWithTargetSum(vector<int>& nums, int k){
        int n = nums.size();
        vector<vector<int>> dp(n,vector<int>(k+1,false));
        //base case
        for(int i=0;i<n;i++) dp[i][0] = true;
        if(nums[0]<=k) dp[0][nums[0]] = true;

        for(int idx=1;idx<n;idx++){
            for(int target=1;target<=k;target++){
                //notPick
                int notPick = dp[idx-1][target];
                //pick
                int pick = 0;
                if(nums[idx]<=target){
                    pick = dp[idx-1][target-nums[idx]];
                }
                dp[idx][target] = pick+notPick;
            }
        }
        return dp[n-1][k];
    }
};

int main(){
    vector<int> arr = {4, 9, 2, 5, 1};
    int k = 10;
    Solution obj;
    cout << obj.countSubsequenceWithTargetSum(arr,k);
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
/*
Algorithm
   From the relation
    dp[i][k] = dp[i-1][k] + dp[i-1][k-arr[i]],
    we only need the previous row.
    ● Use a 1D boolean array prev.
    ● Initialize prev[0] = true.
    ● If arr[0] <= k, set prev[arr[0]] = true.
    ● For each element, build a new cur array using prev.
    ● After processing all elements,return prev[k]
*/

#include <bits/stdc++.h>
using namespace std;

class Solution{
    public:  
    //Tabulation Approach with space optimization
    int countSubsequenceWithTargetSum(vector<int>& nums, int k){
        int n = nums.size();
        vector<int> prev(k+1,false);
        vector<int> curr(k+1,false);
        //base case
        prev[0] = true;
        if(nums[0]<=k) prev[nums[0]] = true;

        for(int idx=1;idx<n;idx++){
            curr[0] = true;
            for(int target=1;target<=k;target++){
                //notPick
                int notPick = prev[target];
                //pick
                int pick = 0;
                if(nums[idx]<=target){
                    pick = prev[target-nums[idx]];
                }
                curr[target] = pick+notPick;
            }
            prev = curr;
        }
        return prev[k];
    }
};

int main(){
    vector<int> arr = {4, 9, 2, 5, 1};
    int k = 10;
    Solution obj;
    cout << obj.countSubsequenceWithTargetSum(arr,k);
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
