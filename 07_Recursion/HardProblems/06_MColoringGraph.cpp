/*
Problem: M-Coloring Problem
Platform: Recursion / Striver A2Z
Difficulty: Medium
Problem Link: "https://www.geeksforgeeks.org/problems/m-coloring-problem-1587115620/1?utm=codolio"
==================================================
Problem Explanation
You are given:
● An undirected graph with N vertices
● A number M representing available colors
Your task is to check whether it is possible to color all vertices such that:
● Each vertex has one color
● No two adjacent vertices have the same color
● You can use at most M colors
Return:
● 1 → if coloring is possible
● 0 → if coloring is not possible

Input: adj[][] = [[1, 2], [0, 2], [0, 1]], m = 2
Output: false
Explanation: It is not possible to color the given graph using only 2 colors because vertices 0, 1, and 2 form a triangle.
==================================================
*/


//Optimal solution (Recursion and Bactracking)
/*
==================================================
Intution:
    Intuition
    We try to assign colors to vertices one by one.
    For each vertex:
        ● Try every color from 1 to M
        ● Check if assigning that color is safe
        ● If safe → move to the next vertex
        ● If not → try another color
        ● If all colors fail → backtrack
    This explores all possible color assignments.
==================================================
*/

/*
==================================================
Algorithm:
    1. Start coloring from vertex 0
    2. For the current vertex:
        ○ Try each color from 1 to M
    3. Use possible() to check:
        ○ No adjacent vertex has the same color
    4. If safe:
        ○ Assign the color
        ○ Recursively color the next vertex
    5. If recursion fails:
        ○ Remove the color (backtrack)
    6. If all vertices are colored successfully:
        ○ Return true
    7. If no color works:
        ○ Return false
==================================================
*/


#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //function to check is it safe to color node with clr
    bool possible(int clr,int node,vector<vector<int>>& adj,vector<int> &colr){
        int n = adj[node].size();
        //check if it's adj is colored with same color or not
        for(int i=0;i<n;i++){
            int neighbour = adj[node][i];
            if(colr[neighbour] == clr) return false;
        }
        return true;
    }
  
    //Recursion and backtracking code
    bool dfs(int node,vector<vector<int>>& adj,vector<int> &colr,int m){
        int n = adj.size();
        //base case
        if(node == n) return true;
        
        //check for all colors upto m
        for(int clr=1;clr<=m;clr++){
            if(possible(clr,node,adj,colr)){  //is it possible to color node with clr
                colr[node] = clr;
                if(dfs(node+1,adj,colr,m)){
                    return true;
                }
                colr[node] = 0;  //colored 0 during backtracking
            }
        }
        return false;
    }
    
    bool graphColoring(vector<vector<int>> &adj, int m) {
        //no of vertices
        int n = adj.size();
        vector<int> colr(n,0);
        return dfs(0,adj,colr,m);
    }
};

int main(){
    vector<vector<int>> adj = {{1,2},{0,2},{0,1}};
    int m = 2;
    Solution obj;
    cout << boolalpha << obj.graphColoring(adj,m);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity:- O(M^N)
    For each vertex, we try M colors
Space Complexity:- O(N)
    Color array + recursion stack
==================================================
*/
