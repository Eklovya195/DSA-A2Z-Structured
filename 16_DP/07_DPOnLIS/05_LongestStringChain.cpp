/*
Problem: 1048. Longest String Chain
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/longest-string-chain/description/?utm=codolio"
==================================================
We are given an array of strings words[].
We need to find the length of the longest string chain.
A string chain follows these rules:
● Each next word is formed by inserting exactly one character into the previous word.
● The order of characters must remain the same.
● The first word can be any word from the array.

Input: words = ["xbc","pcxbcf","xb","cxbc","pcxbc"]
Output: 5
Explanation: All the words can be put in a word chain ["xb", "xbc", "cxbc", "pcxbc", "pcxbcf"].
==================================================
*/

//Memoization Approach
/*
Algorithm:
    We use recursion with memoization to try all possible subsequences.
    Sort all words based on their length in ascending order.
    This ensures that when we process a word, all possible shorter predecessor words are already processed.
    We define a function that works with two variables:
        ● ind: current index we are at
        ● prev_ind: index of the previously taken element in the subsequence
    If no element has been taken yet, prev_ind = -1.
    At every index, we have two choices:
    ● Do not take the current element and move to the next index.
    ● Take the current element if If words[j] can form words[i] by inserting exactly one character, then words[i] can extend the chain ending at j.
    To store overlapping subproblems, we use a 2D DP array:
    ● dp[ind][prev_ind + 1]
    We add 1 to prev_ind because prev_ind can be -1, and array indices cannot be negative.
    Base case:
    ● If we are out of bound, return 0.
    The answer is the maximum length obtained by either taking or not taking the current element.
*/


/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //compare function to check if prev string is precedence or not
    bool compares(string &a,string &b){
        int x = a.size();
        int y = b.size();
        if(x != y+1) return false;
        int cnt = 0;
        int i=0,j=0;
        while(i<x && j<y){
            if(a[i]!=b[j]){
                cnt++;;
                i++;
            }else{
                i++;
                j++;
            }
            if(cnt>1) return false;
        }
        return true;
    }

    int rec(int idx,vector<string> &words,int prevIdx,vector<vector<int>> &dp){
        //base case
        if(idx==words.size()){
            return 0;
        }

        if(dp[idx][prevIdx+1] != -1) return dp[idx][prevIdx+1];
        //pick and not pick
        int notPick = rec(idx+1,words,prevIdx,dp);
        int pick = 0;
        if(prevIdx == -1 || compares(words[idx],words[prevIdx])){
            pick = 1 + rec(idx+1,words,idx,dp);
        }

        return dp[idx][prevIdx+1] = max(pick,notPick);
    }

    //sorting words according to the length of string
    static bool comp(const string &a,const string &b){
        return a.size()<b.size();
    }

    int longestStrChain(vector<string>& words) {
        int n = words.size();
        sort(words.begin(),words.end(),comp);
        //Memoization Approach
        vector<vector<int>> dp(n,vector<int>(n+1,-1));
        return rec(0,words,-1,dp);
    }
};

int main(){
    vector<string> words = {"a","b","ba","bca","bda","bdca"};
    Solution obj;
    cout << obj.longestStrChain(words);
    return 0;
}
*/


/*
==================================================
Complexity Analysis:
Time Complexity: O(n² * m)
    For each word, we compare it with all previous words, and each comparison takes up to m time
where m is the average word length.
Space Complexity: O(n^2) + O(n)
    We use a DP array of size n to store the longest chain length for each word. + Recursion
==================================================
*/



//Tabulation Approach (bottom-up)
/*
Algorithm:
    1. Sort: Arrange the words array in ascending order of string length.
    2. Initialize DP Table: Create a 2D table dp[N + 1][N + 1] initialized to 0, where dp[idx][prevIdx + 1] represents the longest valid chain starting from idx given the previously selected word at prevIdx (shifted by +1 to handle -1).
    3. Iterative State Transitions:
        • Iterate idx backward from N - 1 down to 0.
        • Iterate prevIdx backward from idx - 1 down to -1.
        • Exclude Current Word: notPick = dp[idx + 1][prevIdx + 1].
        • Include Current Word: If prevIdx == -1 or words[idx] is formed by inserting one character into words[prevIdx] (verified via two-pointer comparison), compute pick = 1 + dp[idx + 1][idx + 1].
        • Update State: Set dp[idx][prevIdx + 1] = max(pick, notPick).
    4. Result: Return dp[0][0] (representing idx = 0 and prevIdx = -1)
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //compare function to check if prev string is precedence or not
    bool compares(string &a,string &b){
        int x = a.size();
        int y = b.size();
        if(x != y+1) return false;
        int cnt = 0;
        int i=0,j=0;
        while(i<x && j<y){
            if(a[i]!=b[j]){
                cnt++;;
                i++;
            }else{
                i++;
                j++;
            }
            if(cnt>1) return false;
        }
        return true;
    }

    //sorting words according to the length of string
    static bool comp(const string &a,const string &b){
        return a.size()<b.size();
    }

    int longestStrChain(vector<string>& words) {
        int n = words.size();
        sort(words.begin(),words.end(),comp);
        //Tabulation Approach
        vector<vector<int>> dp(n+1,vector<int>(n+1,0));

        for(int idx=n-1;idx>=0;idx--){
            for(int prevIdx=idx-1;prevIdx>=-1;prevIdx--){
                int notPick = dp[idx+1][prevIdx+1];
                int pick = 0;
                if(prevIdx == -1 || compares(words[idx],words[prevIdx])){
                    pick = 1 + dp[idx+1][idx+1];
                }
                dp[idx][prevIdx+1] = max(pick,notPick);
            }
        }
        return dp[0][0];
    }
};

int main(){
    vector<string> words = {"a","b","ba","bca","bda","bdca"};
    Solution obj;
    cout << obj.longestStrChain(words);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n² * m)
For each word, we compare it with all previous words, and each comparison takes up to m time
where m is the average word length.
Space Complexity: O(n^2)
We use a DP array of size n to store the longest chain length for each word.
==================================================
*/

//Tabulation Approach with space optimization
/*
Algorithm:
    1. Sort: Arrange the words array in ascending order of string length.
    2. Initialize State Arrays: Create two 1D arrays prev and curr of size N + 1 initialized to 0, representing the DP states for idx + 1 and idx respectively (with prevIdx shifted by +1).
    3. Iterative State Transitions:
        • Iterate idx backward from N - 1 down to 0.
        • Iterate prevIdx backward from idx - 1 down to -1.
        • Exclude Current Word: notPick = prev[prevIdx + 1].
        • Include Current Word: If prevIdx == -1 or words[idx] is formed by inserting one character into words[prevIdx] (verified via two-pointer comparison), compute pick = 1 + prev[idx + 1].
        • Update Current Row: Set curr[prevIdx + 1] = max(pick, notPick).
        • Advance Row: Assign prev = curr after completing the inner loop.
    4. Result: Return prev[0] (representing idx = 0 and prevIdx = -1).
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //compare function to check if prev string is precedence or not
    bool compares(string &a,string &b){
        int x = a.size();
        int y = b.size();
        if(x != y+1) return false;
        int cnt = 0;
        int i=0,j=0;
        while(i<x && j<y){
            if(a[i]!=b[j]){
                cnt++;;
                i++;
            }else{
                i++;
                j++;
            }
            if(cnt>1) return false;
        }
        return true;
    }

    //sorting words according to the length of string
    static bool comp(const string &a,const string &b){
        return a.size()<b.size();
    }

    int longestStrChain(vector<string>& words) {
        int n = words.size();
        sort(words.begin(),words.end(),comp);
        //Tabulation Approach with space optimization
        vector<int> prev(n+1,0),curr(n+1,0);

        for(int idx=n-1;idx>=0;idx--){
            for(int prevIdx=idx-1;prevIdx>=-1;prevIdx--){
                int notPick = prev[prevIdx+1];
                int pick = 0;
                if(prevIdx == -1 || compares(words[idx],words[prevIdx])){
                    pick = 1 + prev[idx+1];
                }
                curr[prevIdx+1] = max(pick,notPick);
            }
            prev = curr;
        }
        return prev[0];
    }
};

int main(){
    vector<string> words = {"a","b","ba","bca","bda","bdca"};
    Solution obj;
    cout << obj.longestStrChain(words);
    return 0;
}
*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n² * m)
    For each word, we compare it with all previous words, and each comparison takes up to m time where m is the average word length.
Space Complexity: O(n)
    We use a 2 1DP array of size n to store the longest chain length for each word.
==================================================
*/

//Contructive Algorithm Method
/*
Core idea: Instead of tracking (idx, prevIdx), 
define dp[i] as the length of the longest strictly increasing subsequence that ends at index i.
Algorithm:
    We use Dynamic Programming to solve this problem.
    1. Sort all words based on their length in ascending order.
    This ensures that when we process a word, all possible shorter predecessor words are already processed.
    2. Create a DP array dp[] where:
        ○ dp[i] stores the length of the longest string chain ending at words[i].
        ○ Initially, dp[i] = 1 because every word alone forms a chain of length 1.
    3. For each word at index i, check all previous words j < i:
        ○ If words[j] can form words[i] by inserting exactly one character, then words[i] can
        extend the chain ending at j.
        ○ If dp[j] + 1 > dp[i], update dp[i].
    4. To check if a word t is a valid predecessor of s:
        ○ Length of s must be exactly one more than t.
        ○ Traverse both strings using two pointers and allow exactly one extra character in s.
    5. Keep track of the maximum value in dp[], which is the length of the longest string chain.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //compare function to check if prev string is precedence or not
    bool compares(string &a,string &b){
        int x = a.size();
        int y = b.size();
        if(x != y+1) return false;
        int cnt = 0;
        int i=0,j=0;
        while(i<x && j<y){
            if(a[i]!=b[j]){
                cnt++;;
                i++;
            }else{
                i++;
                j++;
            }
            if(cnt>1) return false;
        }
        return true;
    }

    //sorting words according to the length of string
    static bool comp(const string &a,const string &b){
        return a.size()<b.size();
    }

    int longestStrChain(vector<string>& words) {
        int n = words.size();
        sort(words.begin(),words.end(),comp);
        //constructive ALgorithm
        vector<int> dp(n,1);

        int maxi = 1;
        for(int i=1;i<n;i++){
            for(int j=0;j<i;j++){
                if(compares(words[i],words[j])){
                    dp[i] = max(dp[i], 1 + dp[j]);
                }
            }
            maxi = max(maxi,dp[i]);
        }
        return maxi;
    }
};


int main(){
    vector<string> words = {"a","b","ba","bca","bda","bdca"};
    Solution obj;
    cout << obj.longestStrChain(words);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(n² * m)
    For each word, we compare it with all previous words, and each comparison takes up to m time where m is the average word length.
Space Complexity: O(n)
    We use a DP array of size n to store the longest chain length for each word.
==================================================
*/