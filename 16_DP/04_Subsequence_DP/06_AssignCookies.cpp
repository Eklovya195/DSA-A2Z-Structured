/*
Problem: Count Subsets with Sum K (DP-19)
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/assign-cookies?utm=codolio"
    practice here 0/1 kanpsack:- "https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1"
==================================================
A teacher wants to distribute cookies to students.
Each student can get at most one cookie.
● student[i] = minimum cookie size required by the ith student
● cookie[j] = size of the jth cookie
● A cookie can be assigned if cookie[j] >= student[i]
The task is to maximize the number of students who get a cookie.

Example 2
Student = [1, 2]
Cookie = [1, 2, 3]
Sorted arrays remain the same.
● Cookie 1 → student 1
● Cookie 2 → student 2
So 2 students are satisfied.
==================================================
*/

//Leetcode Question is not solved by dp approach as dp time complexity will be O(n*m) 
//which is (3*10^4)*(3*10^4) = (9*10^8)
//which gives tle in leetcode as it handles only upto 10^8
//to solve leetcode question use Greedy and 2 pointer approach

//Memoization Approach
/*
Algorithm:
   ● Sort both arrays.
    ● Use recursion to try all possibilities.
    ● State: (studentIndex, cookieIndex)
    ● Choices:
        ○ Skip current cookie.
        ○ If cookie can satisfy student, assign it.
    ● Store results in a 2D DP table to avoid recomputation.
    ● Stop when all students or cookies are processed.
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int solve(int i, int j, vector<int>& g, vector<int>& s, vector<vector<int>>& dp) {
        // Base case: ran out of children or cookies
        if (i < 0 || j < 0) return 0;

        if (dp[i][j] != -1) return dp[i][j];

        //Do not give cookie j to child i
        int notPick = solve(i, j - 1, g, s, dp);

        //Give cookie j to child i (if large enough)
        int pick = 0;
        if (s[j] >= g[i]) {
            pick = 1 + solve(i - 1, j - 1, g, s, dp);
        }

        return dp[i][j] = max(pick, notPick);
    }

    int findContentChildren(vector<int>& g, vector<int>& s) {
        int n = g.size();
        int m = s.size();
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());

        vector<vector<int>> dp(n, vector<int>(m, -1));
        return solve(n - 1, m - 1, g, s, dp);
    }
};


int main() {
    vector<int> student = {1, 2, 3};
    vector<int> cookie = {1, 1};
    Solution obj;
    cout << obj.findContentChildren(student, cookie);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every student–cookie pair is evaluated once.
Space Complexity: O(n × m) + O(n + m)
    DP table + recursion stack.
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
    Sort both arrays.
    ● Create a DP table where dp[i][j] represents the maximum students satisfied using students from i and cookies from j.
    ● Fill the table bottom-up.
    ● At each cell:
        ○ Skip cookie.
        ○ Assign cookie if possible.
    ● Final answer is at dp[n][m].
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        int n = g.size();
        int m = s.size();
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());

        // Shifted by +1 so index 0 handles the base case (i < 0 or j < 0)
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                //not pick
                int notPick = dp[i][j - 1];
                //pick
                int pick = 0;
                if (s[j - 1] >= g[i - 1]) {
                    pick = 1 + dp[i - 1][j - 1];
                }
                dp[i][j] = max(pick, notPick);
            }
        }
        return dp[n][m];
    }
};


int main() {
    vector<int> student = {1, 2};
    vector<int> cookie = {1, 2, 3};
    Solution obj;
    cout << obj.findContentChildren(student, cookie);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
Space Complexity: O(n × m)
==================================================
*/

//Optimal Greedy Approach
/*
Algorithm
    ● Sort both arrays.
    ● Use two pointers:
        ○ One for students
        ○ One for cookies
    ● If the current cookie satisfies the current student:
        ○ Assign it and move both pointers.
    ● Otherwise:
        ○ Skip the cookie.
    ● Count how many students are satisfied.
    This works because we always give the smallest possible cookie to the least greedy
    student, leaving bigger cookies for others.
*/
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        int n = g.size();
        int m = s.size();
        int cnt = 0;
        sort(g.begin(),g.end());
        sort(s.begin(),s.end());
        int i=0,j=0;
        while(i<n && j<m){
            if(s[j]>=g[i]){
                cnt++;
                i++;
            }
            j++;
        }
        return cnt;
    }
};

int main() {
    vector<int> student = {1, 2};
    vector<int> cookie = {1, 2,3};
    Solution obj;
    cout << obj.findContentChildren(student, cookie);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(nlogn + mlogm)
    Sorting both arrays.
Space Complexity: O(1)
    No extra space used.
==================================================
*/