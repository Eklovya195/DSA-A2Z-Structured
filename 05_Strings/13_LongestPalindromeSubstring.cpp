/*
Problem: 5. Longest Palindromic Substring
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/longest-palindromic-substring/description/?utm=codolio"
==================================================
Given a string s, return the longest substring of s that is a palindrome.
A palindrome reads the same forward and backward.

Input: s = "babad"
Output: "bab"
Explanation: "aba" is also a valid answer.
==================================================
*/

/*
==================================================
Algorithm:
    1. Initialize variables:
        • Let n be the length of the input string s.
        • Create an empty string ans to store the longest palindrome found.
        • Set maxlen = 0 to track the maximum length found so far.
    2. Outer Loop (Start Index): Loop i from 0 to n - 1:
        • Initialize an empty string t = "" to build substrings starting at index i.
    3. Inner Loop (End Index): Loop j from i to n - 1:
        • Append the character s[j] to t.
        • Let m be the current length of t.
        • Check if t is a palindrome using the helper function ispalindrome(t, m).
        • If true and m > maxlen
            • Update maxlen = m.
            • Update ans = t.
    4. Return Result: After both loops finish, return ans.

==================================================
*/

//Brute Force solution (O(n^3))
/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool ispalindrome(const string &t,int m){
        if(m==1) return true;
        return equal(t.begin(),t.begin()+ m/2,t.rbegin());
    }

    string longestPalindrome(string s) {
        int n = s.size();
        string ans = "";
        int maxlen = 0;
        for(int i=0;i<n;i++){
            string t = "";
            for(int j=i;j<n;j++){
                t += s[j];
                int m = t.size();
                if(ispalindrome(t,m)){
                    if(m>maxlen){
                        maxlen = m;
                        ans = t;
                    }
                }
            }
        }
        return ans;
    }
};

int main(){
    string s = " babad";
    Solution obj;
    cout << obj.longestPalindrome(s);
    return 0;
}
*/

/*
==================================================
• Time Complexity: O(n³)
    Two nested loops generate O(n²) substrings, and checking each substring takes O(n) time.
• Space Complexity: O(n)
    Extra space is used to store the temporary substring t and the final answer ans
==================================================
*/

//Optimal Solution
/*
Algorithm:
==================================================
    1. Handle Edge Cases: If the string length n is 0 or 1, return s immediately.
    2. Track Indices: Initialize start = 0 and maxLen = 1 instead of copying strings repeatedly inside loops.
    3. Iterate Through Centers: Loop i from 0 to n - 1:
        • Odd-length check: Expand outward starting with left = i and right = i.
        • Even-length check: Expand outward starting with left = i and right = i + 1.
    4. Expansion Logic:
        • While left >= 0, right < n, and s[left] == s[right], decrement left and increment right.
        • Once the loop stops, calculate the valid palindrome length as right - left - 1.
        • If this length is greater than maxLen, update maxLen and set start = left + 1.
    5. Return Result: Return s.substr(start, maxLen).
==================================================
*/
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    void expandAroundCenter(const string& t,int i,int j,int& start,int& maxLen){
        while(i>=0 && j<t.size() && t[i]==t[j]){
            i--;
            j++;
        }
        int currLen = j-i-1;
        if(currLen>maxLen){
            maxLen = currLen;
            start = i+1;
        }
    }

    string longestPalindrome(string s) {
        int n = s.size();
        if(n<=1) return s;
        int start = 0;
        int maxLen = 1;
        //expand around center technique used here
        for(int i=0;i<n;i++){
            expandAroundCenter(s,i,i,start,maxLen); //check odd length palindrome
            expandAroundCenter(s,i,i+1,start,maxLen);  //check even length palindrome
        }
        return s.substr(start,maxLen);
    }
};

int main(){
    string s = " babad";
    Solution obj;
    cout << obj.longestPalindrome(s);
    return 0;
}

/*
==================================================
• Time Complexity: O(n²)
    each string expand upto n
• Space Complexity: O(1)
    no extra data structure is used
==================================================
*/