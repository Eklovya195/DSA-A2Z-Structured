/*
Problem:  Rat in Maze
Platform: Recursion / Striver A2Z
Difficulty: Medium
Problem Link: "https://www.geeksforgeeks.org/problems/rat-in-a-maze-problem/1?utm=codolio"
==================================================
Problem Explanation
You are given a square grid of size n × n consisting of 0s and 1s.
● The rat starts at (0, 0)
● The destination is (n-1, n-1)
● The rat can move in four directions:
○ D → Down
○ L → Left
○ R → Right
○ U → Up
Rules
1. The rat can move only to cells with value 1
2. A cell with value 0 is blocked
3. A cell cannot be visited more than once in the same path
4. If the starting cell (0,0) is 0, no path exists
5. You must return all possible paths in lexicographical order

Input: maze[][] = [[1, 0, 0, 0], [1, 1, 0, 1], [1, 1, 0, 0], [0, 1, 1, 1]]
Output: ["DDRDRR", "DRDDRR"]
Explanation: There are two valid paths from the source cell (0, 0) to the destination cell (3, 3).
==================================================
*/


//Optimal Approach
// Approach:This code uses a Depth-First Search (DFS) with Backtracking algorithm to find all valid paths from (0, 0) to (n - 1, n - 1) in lexicographical order.
/*
Algorithm:
    1. Edge Case Check (ratInMaze):
        • Check if the maze is empty (n == 0), the start cell (0, 0) is blocked (0), or the destination (n - 1, n - 1) is blocked (0). If any condition is true, return an empty list immediately.
    2. Initialization:
        • Create an empty result list ans, an empty path tracker string s, and an n × n vis matrix initialized to 0 to keep track of cells in the current path.
        • Start the recursive dfs from (0, 0).
    3. Base Case (dfs):
        • If row == n - 1 and col == n - 1, the rat has reached the destination. Add the current path string s to ans and return.
    4. Mark Current Cell:
        • Set vis[row][col] = 1 so the rat does not revisit the same cell in a cycle within the current path.
    5. Explore All 4 Directions (Lexicographical Order):
        • Loop through the 4 directions in alphabetical order (D → L → R → U) using drow, dcol, and dir = "DLRU".
        • Calculate the next coordinates (nrow, ncol).
        • Verify that (nrow, ncol) is inside grid bounds, is an open path (maze[nrow][ncol] == 1), and has not been visited yet (!vis[nrow][ncol]).
    6. Recurse & Backtrack:
        • Append the direction character dir[i] to s.
        • Recursively call dfs for (nrow, ncol).
        • Backtrack: Remove the last character from s (s.pop_back()) after returning from the recursive call to explore other directions cleanly.
    7. Unmark Cell:
        • Reset vis[row][col] = 0 before exiting the function so other independent paths can pass through this cell.
    8. Return Result:
        • Return ans (already sorted because directions were explored in "DLRU" order)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    void dfs(int row,int col,vector<vector<int>>& maze,string& s,vector<string>& ans,vector<vector<int>>& vis){
        int n = maze.size();
        //base case
        if(row == n-1 && col == n-1){
            ans.push_back(s);
            return;
        }
        
        vis[row][col] = 1;
        int drow[4] = {1,0,0,-1};
        int dcol[4] = {0,-1,1,0};
        string dir = "DLRU";
        
        for(int i=0;i<4;i++){
            int nrow = row + drow[i];
            int ncol = col + dcol[i];
            if(nrow>=0 && nrow<n && ncol>=0 && ncol<n && maze[nrow][ncol] == 1 && !vis[nrow][ncol]){
                s.push_back(dir[i]);
                dfs(nrow,ncol,maze,s,ans,vis);
                //pop out in baktracking
                s.pop_back();
            }
        }
        
        //make unvisited for another string
        vis[row][col] = 0;
    }
  
    vector<string> ratInMaze(vector<vector<int>>& maze) {
        int n = maze.size();
        vector<string> ans;
        //edge cases
        if(n==0 || maze[0][0] == 0 || maze[n-1][n-1] == 0){
            return ans;
        }
        string s = "";
        vector<vector<int>> vis(n,vector<int>(n,0));
        dfs(0,0,maze,s,ans,vis);
        //as we use string dir as DLRU we don't need to sort thw answer
        // sort(ans.begin(),ans.end());
        return ans;
    }
};

int main(){
    vector<vector<int>> maze = {{1,0,0,0},{1,1,0,1},{1,1,0,0},{0,1,1,1}};
    Solution obj;
    vector<string> ans = obj.ratInMaze(maze);
    for(const auto& string:ans){
        cout << string << " ";
    }
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(4^(n*n))
    In the worst case, the rat explores all 4 directions from every cell.
Space Complexity: O(n*n)
    For the visited matrix and recursion stack.
==================================================
*/