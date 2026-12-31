/*
Problem: 1547. Minimum Cost to Cut a Stick
Platform: DP / Striver A2Z
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/minimum-cost-to-cut-a-stick/description/?utm=codolio"
==================================================
We are given a stick of length n and an array cuts of size c.
Each value in cuts represents a position where the stick must be cut.
Every cut costs the current length of the stick segment being cut.
We must perform all cuts, but we can choose the order.
The goal is to find the minimum total cost.

==================================================
*/

//Recursive Approach
/*
Algorithm:
    This problem depends on the order of cuts, so we use Partition DP.
    Steps:
    1. First sort the cuts array.
    2. Add 0 at the start and n at the end to represent stick boundaries.
    3. Define a recursive function f(i, j):
        ○ It returns the minimum cost to cut between cuts[i] and cuts[j].
    4. Base case:
        ○ If i > j, there are no cuts to make, so cost = 0.
    5. For every possible cut index ind from i to j:
        ○ Cost of current cut = cuts[j+1] - cuts[i-1]
        ○ Add cost of left part: f(i, ind-1)
        ○ Add cost of right part: f(ind+1, j)
    6. Return the minimum cost among all choices
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int i,int j,vector<int>& cuts){
        //base case
        if(i>j) return 0;

        int mini = 1e9;
        for(int idx=i;idx<=j;idx++){
            int cost = cuts[j+1]-cuts[i-1] + f(i,idx-1,cuts) + f(idx+1,j,cuts);
            mini = min(mini,cost);
        }
        return mini;
    }

    int minCost(int n, vector<int>& cuts) {
        int c = cuts.size();
        //Recursive Approach
        //insert 0 at start and n at the end of cuts
        // cuts = 0,1,3,4,5,7
        cuts.push_back(n);
        cuts.insert(cuts.begin(),0);
        sort(cuts.begin(),cuts.end());
        return f(1,c,cuts);
    }
};

int main(){
    vector<int> cuts = {1,3,4,5};
    int n = 7;
    Solution obj;
    cout << obj.minCost(n,cuts);
    return 0;
}
*/


/*
==================================================
Complexity Analysis:
Time Complexity: O(2^C)
    All possible cut orders are tried recursively.
Space Complexity: O(C)
    Recursive stack depth.
==================================================
*/


//Memoization Approach
/*
Algorithm:
    The recursive solution has overlapping subproblems.
    We store results in a DP table to avoid recomputation.
    Steps:
    1. Use a 2D dp array where dp[i][j] stores minimum cost for cuts i to j.
    2. Initialize dp with -1.
    3. Before computing f(i,j), check dp[i][j].
    4. If already computed, return it.
    5. Otherwise compute using recursion and store in dp
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int f(int i,int j,vector<int>& cuts,vector<vector<int>>& dp){
        //base case
        if(i>j) return 0;

        if(dp[i][j] != -1) return dp[i][j];
        int mini = 1e9;
        for(int idx=i;idx<=j;idx++){
            int cost = cuts[j+1]-cuts[i-1] + f(i,idx-1,cuts,dp) + f(idx+1,j,cuts,dp);
            mini = min(mini,cost);
        }
        return dp[i][j] = mini;
    }

    int minCost(int n, vector<int>& cuts) {
        int c = cuts.size();
        //insert 0 at start and n at the end of cuts
        // cuts = 0,1,3,4,5,7
        cuts.push_back(n);
        cuts.insert(cuts.begin(),0);
        sort(cuts.begin(),cuts.end());
        //Memoization Approach
        vector<vector<int>> dp(c+1,vector<int>(c+1,-1));
        return f(1,c,cuts,dp);
    }
};

int main(){
    vector<int> cuts = {1,3,4,5};
    int n = 7;
    Solution obj;
    cout << obj.minCost(n,cuts);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(C³)
    There are C² states and for each we try C cuts.
Space Complexity: O(C²)
    DP table + recursion stack.
==================================================
*/



//Tabulation Approach (bottom-up)
/*
Algorithm:
    We convert memoization into bottom-up DP.
    Steps:
    1. Sort cuts and add 0 and n.
    2. Create dp table initialized with 0.
    3. dp[i][j] represents minimum cost for cuts i to j.
    4. Fill dp by increasing segment length:
        ○ i moves from c to 1
        ○ j moves from i to c
    5. For every possible cut ind between i and j:
        ○ dp[i][j] = min(dp[i][j],cuts[j+1]-cuts[i-1] + dp[i][ind-1] + dp[ind+1][j])
    6. Final answer is dp[1][c].
*/


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        int c = cuts.size();
        //insert 0 at start and n at the end of cuts
        // cuts = 0,1,3,4,5,7
        cuts.push_back(n);
        cuts.insert(cuts.begin(),0);
        sort(cuts.begin(),cuts.end());
        //Tabulation Approach
        vector<vector<int>> dp(c+2,vector<int>(c+2,0));
        
        for(int i=c;i>=1;i--){
            for(int j=i;j<=c;j++){
                int mini = 1e9;
                for(int idx=i;idx<=j;idx++){
                    int cost = cuts[j+1]-cuts[i-1] + dp[i][idx-1] + dp[idx+1][j];
                    mini = min(mini,cost);
                }
                dp[i][j] = mini;
            }
        }
        return dp[1][c];
    }
};

int main(){
    vector<int> cuts = {1,3,4,5};
    int n = 7;
    Solution obj;
    cout << obj.minCost(n,cuts);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(C³)
    Three nested loops over cuts.
Space Complexity: O(C²)
    2D DP table used.
==================================================
*/



