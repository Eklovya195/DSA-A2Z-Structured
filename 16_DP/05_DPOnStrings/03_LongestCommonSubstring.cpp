/*
Problem: Longest Common Substring
Platform: DP / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/longest-common-substring1452/1?utm=codolio"
 Similar Question on leetcode: "https://leetcode.com/problems/maximum-length-of-repeated-subarray/description/"
==================================================
Given two strings str1 and str2, we need to find the length of the longest common
substring between them.
A substring is a contiguous sequence of characters, meaning characters must appear
continuously without gaps.
Example 1:
str1 = "abcde", str2 = "abfce"
The longest common substring is "ab", so the answer is 2.
Example 2:
str1 = "abcdxyz", str2 = "xyzabcd"
The longest common substring is "abcd", so the answer is 4.
The key difference from LCS is that here continuity is mandatory. If characters do not match,
the substring breaks immediately.
==================================================
*/

//Tabulation Approach
/*
Algorithm:
    We use dynamic programming to build a table where each cell stores the length of the longest
    common substring ending at those indices.
    Steps:
    1. Let n be the length of str1 and m be the length of str2.
    2. Create a DP table dp[n+1][m+1] initialized with 0.
    3. Traverse both strings:
        ○ If str1[i-1] == str2[j-1], it means the substring can be extended, so
            dp[i][j] = 1 + dp[i-1][j-1]
        ○ If they do not match, continuity breaks, so
            dp[i][j] = 0
    4. Keep track of the maximum value found in the DP table, because the longest common
    substring may end anywhere, not necessarily at the last index.
    5. Return this maximum value as the answer.    
*/

/*
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n+1,vector<int>(m+1,0));
        int ans = 0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(s1[i-1] == s2[j-1]){
                    dp[i][j] = 1 +dp[i-1][j-1];
                    ans = max(ans,dp[i][j]);
                }
                //match here is the changes made
                else dp[i][j] = 0;
            }
        }
        return ans;
    }
};

int main(){
    string s1 = "ABCDGH";
    string s2 = "ACDGHR";
    Solution obj;
    int ans = obj.longCommSubstr(s1,s2);
    cout << ans;
    return 0;
}

*/

/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    Every pair of characters from both strings is compared once.
Space Complexity: O(n × m)
    A 2D DP table of size (n+1) × (m+1) is used
==================================================
*/

//beacuse here next row same col and next row next col is used only
//Tabulation With space Optimization
/*
Algorithm:
    From the tabulation relation:
    dp[i][j] = 1 + dp[i-1][j-1]
    We observe that:
    ● To compute the current row, we only need the previous row.
    ● So instead of a full 2D table, we can use two 1D arrays:
    ○ prev → previous row
    ○ curr → current row
    Steps:
    1. Initialize two arrays prev and cur of size m+1 with 0.
    2. Traverse the strings:
    ○ If characters match,
        curr[j] = 1 + prev[j-1]
    ○ Else,
        curr[j] = 0
    3. Update the maximum length found.
    4. After each row, assign prev = curr.
    5. Return the maximum length.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    //Tabulation Approach with space optimization
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> prev(m+1,0),curr(m+1,0);
        int ans = 0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                //not match (-1 to idx because of index shifting to right)
                if(s1[i-1] == s2[j-1]){
                    curr[j] = 1 + prev[j-1];
                    ans = max(ans,curr[j]);
                }
                //match here is the changes made
                else curr[j] = 0;
            }
            prev = curr;
        }
        return ans;
    }
};

int main(){
    string s1 = "ABCDGH";
    string s2 = "ACDGHR";
    Solution obj;
    int ans = obj.longCommSubstr(s1,s2);
    cout << ans;
    return 0;
}



/*
==================================================
Complexity Analysis:
Time Complexity: O(n × m)
    All character pairs are still processed once.
Space Complexity: O(m)
    Only two 1D arrays of size m+1 are used instead of a full 2D DP table.
==================================================
*/
