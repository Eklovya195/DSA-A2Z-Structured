/*
Problem: Matrix Chain Multiplication
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1?utm=codolio"
==================================================
We are given an array arr of size n+1.
This array represents n matrices such that:
● Matrix A1 has dimension arr[0] x arr[1]
● Matrix A2 has dimension arr[1] x arr[2]
● …
● Matrix An has dimension arr[n-1] x arr[n]
Our task is to find the minimum number of scalar multiplications needed to multiply all
matrices together.
The order of multiplication matters because matrix multiplication cost depends on dimensions.

Example:
arr = [40, 20, 30, 10, 30]
Best order is ((A1 × (A2 × A3)) × A4)
Minimum cost = 26000
==================================================
*/

//Recursive Approach
/*
Algorithm:
    This is a classic partition DP problem.
    1. We define a function f(i, j) that returns the minimum cost to multiply matrices from Ai to Aj.
    2. Base case:
        ○ If i == j, there is only one matrix, so no multiplication is needed. Return 0.
    3. Try all possible partitions:
        ○ For k from i to j-1, split the chain into:
            ■ f(i, k)
            ■ f(k+1, j)
    4. steps calculation:
        ○ steps = f(i, k) + f(k+1, j) + (arr[i-1] * arr[k] * arr[j])
    5. Return the minimum steps among all partitions.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int f(int i,int j,vector<int>& arr){
        //base case
        if(i==j) return 0;
        
        int mini = 1e9;
        for(int k=i;k<j;k++){
            int steps = (arr[i-1]*arr[k]*arr[j])+f(i,k,arr)+f(k+1,j,arr);
            mini = min(mini,steps);
        }
        return mini;
    }
  
    int matrixMultiplication(vector<int> &arr) {
        int n = arr.size();
        //Recursive Approach
        return f(1,n-1,arr);
    }
};

int main(){
    vector<int> nums = {2,1,3,4};
    Solution obj;
    cout << obj.matrixMultiplication(nums);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(2ⁿ) -> exponential
    Every possible parenthesization is explored recursively.
Space Complexity: O(n)
    Maximum recursion depth is n.
==================================================
*/


//Memoization Approach
/*
Algorithm:
    The recursive approach has overlapping subproblems, so we store results
    1. Create a 2D dp array where dp[i][j] stores the minimum steps to multiply matrices from i to j.
    2. Initialize dp with -1.
    3. Before computing f(i, j), check:
        ○ If dp[i][j] is already computed, return it.
    4. Otherwise, compute using the same recursive logic and store the result in dp[i][j].
    5. Final answer is dp[1][n-1].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int f(int i,int j,vector<int>& arr,vector<vector<int>>& dp){
        //base case
        if(i==j) return 0;
        
        if(dp[i][j] != -1) return dp[i][j];
        int mini = 1e9;
        for(int k=i;k<j;k++){
            int steps = (arr[i-1]*arr[k]*arr[j])+f(i,k,arr,dp)+f(k+1,j,arr,dp);
            mini = min(mini,steps);
        }
        return dp[i][j] = mini;
    }
  
    int matrixMultiplication(vector<int> &arr) {
        int n = arr.size();
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(n,-1));
        return f(1,n-1,arr,dp);
    }
};

int main(){
    vector<int> nums = {2,1,3,4};
    Solution obj;
    cout << obj.matrixMultiplication(nums);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n³)
    There are O(n²) states (i, j) and for each we try O(n) partitions.
Space Complexity: O(n²) + O(n)
    We use a 2D dp table of size n × n and recursion stack of O(n).
==================================================
*/



//Tabulation Approach (bottom-up)
/*
Algorithm:
    We solve this using tabulation (bottom-up DP).
    1. Create a 2D DP array dp where:
        ○ dp[i][j] represents the minimum cost to multiply matrices from Ai to Aj.
    2. Initialize:
        ○ dp[i][i] = 0 because a single matrix needs no multiplication.
    3. Fill the table by increasing chain length:
        ○ Start from chains of length 2 up to n−1.
    4. For each pair (i, j), try all possible split points k:
        ○ steps = dp[i][k] + dp[k+1][j] + nums[i-1] × nums[k] × nums[j]
    5. Store the minimum steps for dp[i][j].
    6. Final answer is stored in dp[1][n−1].
*/


#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int matrixMultiplication(vector<int> &arr) {
        int n = arr.size();
        //Tabulation Approach
        int dp[n][n];
        //base case
        for(int i=0;i<n;i++) dp[i][i] = 0;
        
        for(int i=n-1;i>=1;i--){
            for(int j=i+1;j<n;j++){
                int mini = 1e9;
                for(int k=i;k<j;k++){
                    int steps = (arr[i-1]*arr[k]*arr[j])+dp[i][k]+dp[k+1][j];
                    mini = min(mini,steps);
                }
                dp[i][j] = mini;
            }
        }
        return dp[1][n-1];
    }
};

int main(){
    vector<int> nums = {2,1,3,4};
    Solution obj;
    cout << obj.matrixMultiplication(nums);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N³)
    We use three nested loops: chain length, start index, and split point.
Space Complexity: O(N²)
    A 2D DP table is used to store minimum multiplication costs.
==================================================
*/



