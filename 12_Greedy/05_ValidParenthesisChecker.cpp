/*
Problem: 678. Valid Parenthesis String
Platform: Greedy Algorithms / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/valid-parenthesis-string/description/?utm=codolio"
==================================================
You are given a string s that contains only three characters:
'(', ')', and '*'.
The string is considered valid if:
● Every '(' has a corresponding ')'.
● Every ')' has a corresponding '('.
● '(' always comes before its matching ')'.
● '*' can act as:
    ○ '('
    ○ ')'
    ○ an empty string ""
You need to determine whether the string can be interpreted as a valid parenthesis string.
Example:
Input: s = (*))
Here * can be replaced with '(', making the string (()), which is valid.
Input: s = *(()
No replacement of * can make the string valid, so the result is false

Input: s = "(*))"
Output: true
==================================================
*/

// Approach 1: Brute Force (Recursion / Backtracking)
/*
Algorithm
We try all possible interpretations of '*'.
Steps:
    1. Use a recursive function with:
        ○ current index i
        ○ count of currently open brackets open
    2. If open < 0, return false (too many closing brackets).
    3. If we reach the end of the string:
        ○ return true if open == 0
        ○ otherwise return false
    4. If current character is:
        ○ '(' → increase open
        ○ ')' → decrease open
        ○ '*' → try all three cases:
            ■ treat as empty
            ■ treat as '('
            ■ treat as ')'
    5. If any recursive path returns true, the string is valid.
*/

/*

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //DP solution
    bool func(const string &s,int idx,int cnt){
        //base case
        if(cnt<0) return false;
        if(idx==s.size()) return cnt==0;

        //open parenthesis
        if(s[idx]=='('){
            func(s,idx+1,cnt+1);;
        }
        //close parenthesis
        if(s[idx]==')'){
            func(s,idx+1,cnt-1);
        }
        //star
        return func(s,idx+1,cnt+1) || func(s,idx+1,cnt-1) || func(s,idx+1,cnt);
    }
    bool checkValidString(string s) {
        int n = s.size();
        return func(s,0,0);
    }
};

int main(){
    string s = "(";
    Solution obj;
    cout << obj.checkValidString(s);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(3^n) in the worst case
    Every '*' creates three recursive branches.
Space Complexity: O(n)
    Due to recursion stack depth
==================================================
*/

//Approach 2: DP Solution (Memoization)
    // func(idx,cnt)
/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //DP solution
    bool func(const string &s,int idx,int cnt,vector<vector<int>> &dp){
        //base case
        if(cnt<0) return false;
        if(idx==s.size()) return cnt==0;
        
        if(dp[idx][cnt]!=-1) return dp[idx][cnt];

        //open parenthesis
        if(s[idx]=='('){
            return dp[idx][cnt] = func(s,idx+1,cnt+1,dp);;
        }
        //close parenthesis
        if(s[idx]==')'){
            return dp[idx][cnt] = func(s,idx+1,cnt-1,dp);
        }
        //star
        return dp[idx][cnt] = func(s,idx+1,cnt+1,dp) || func(s,idx+1,cnt-1,dp) || func(s,idx+1,cnt,dp);
    }
    bool checkValidString(string s) {
        int n = s.size();
        vector<vector<int>> dp(n,vector<int>(n+1,-1));
        return func(s,0,0,dp);
    }
};

int main(){
    string s = "(";
    Solution obj;
    cout << obj.checkValidString(s);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n^2) in the worst case
Space Complexity: O(n^2) + O(n)
==================================================
*/

//Approach 3: Greedy Approach (Optimal)
/*
    Instead of checking all combinations, we track a range of possible open brackets.
    Maintain:
    ● minOpen: minimum possible open brackets
    ● maxOpen: maximum possible open brackets
    Steps:
    1. Traverse the string from left to right.
    2. For each character:
        ○ '(' → minOpen++, maxOpen++
        ○ ')' → minOpen--, maxOpen--
        ○ '*' →
            ■ minOpen-- (treat as ')')
            ■ maxOpen++ (treat as '(')
    3. If maxOpen < 0, return false.
    4. Ensure minOpen never goes below 0.
    5. At the end, if minOpen == 0, return true.
   
    minOpen
    👉 Is point tak minimum kitne '(' open ho sakte hain
    (optimistically * ko ')' ya empty maan ke)
    maxOpen
    👉 Is point tak maximum kitne '(' open ho sakte hain
    (optimistically * ko '(' maan ke)
*/
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        int n = s.size();
        int mini = 0,maxi = 0;
        for(int i=0;i<n;i++){
            if(s[i]=='('){
                mini++;
                maxi++;
            }
            else if(s[i]==')'){
                mini--;
                maxi--;
            }
            else{
                mini--;
                maxi++;
            }
            if(mini<0) mini = 0;
            if(maxi<0) return false;
        }
        return mini == 0;
    }
};

int main(){
    string s = "(";
    Solution obj;
    cout << obj.checkValidString(s);
    return 0;
}
/*
==================================================
Complexity Analysis:
Time Complexity: O(n)
Space Complexity: O(1)
==================================================
*/