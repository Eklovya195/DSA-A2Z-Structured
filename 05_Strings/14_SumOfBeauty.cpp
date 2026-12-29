/*
Problem: 1781. Sum of Beauty of All Substrings
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/sum-of-beauty-of-all-substrings/description/?utm=codolio"
==================================================
Problem Recap
The beauty of a string =
(max frequency of any character) − (min frequency of any character)
Ignore characters with zero frequency
You need to compute the sum of beauty values of all substrings of a given string s

Input: s = "aabcb"
Output: 5
Explanation: The substrings with non-zero beauty are ["aab","aabc","aabcb","abcb","bcb"], each with beauty equal to 1.
==================================================
*/

/*
==================================================
Algorithm:
    1. Initialize Variables:
        • Let n be the length of the input string s.
        • Create an empty hash map mp to store the frequency of each character.
        • Set ans = 0 to accumulate the total beauty sum.
    2. Outer Loop (Start Index): Loop i from 0 to n - 1:
        • Increment the frequency of the starting character s[i] in mp.
    3. Inner Loop (End Index): Loop j from i + 1 to n - 1:
        • Increment the frequency of the current character s[j] in mp.
        • Initialize mini = 10⁹ (a very large number) and maxi = -1.
        • Find Min & Max Frequencies: Iterate through every (character, count) pair in mp:
            • Update maxi = max(maxi, count).
            • Update mini = min(mini, count).
        • Add the beauty of the current substring (maxi - mini) to ans.
    4. Reset Frequency Map: After the inner loop finishes for index i, clear mp so it is empty for the next starting index.
    5. Return Result: Return ans
==================================================
*/

//(O(n^2)) this is first appraoch that comes to my mind
//but here there is hashmap overhead that is present 
/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int beautySum(string s) {
        int n = s.size();
        unordered_map<char,int> mp;
        int ans = 0;
        for(int i=0;i<n;i++){
            mp[s[i]]++;
            for(int j=i+1;j<n;j++){
                mp[s[j]]++;
                int mini = 1e9;
                int maxi = -1;
                for(auto it:mp){
                    maxi = max(maxi,it.second);
                    mini = min(mini,it.second);
                }
                ans += maxi-mini;
            }
            mp.clear();
        }
        return ans;
    }
};

int main(){
    string s = "aabcb";
    Solution obj;
    cout << obj.beautySum(s);
    return 0;
}
*/

/*
==================================================
• Time Complexity: O(n² · K)
    Where n is the string length and K is the number of unique characters (at most 26 for lowercase English letters, making it effectively O(26 · n²) or O(n²)).
• Space Complexity: O(K)
    The hash map stores at most K unique characters (effectively O(1) space for a fixed alphabet size)
==================================================
*/

//Optimal Solution
/*
==================================================
Algorithm:
1. Initialize Variables:
	• Let n be the length of the input string s.
	• Set ans = 0 to accumulate the total beauty sum.
2. Outer Loop (Start Index): Loop i from 0 to n - 1:
	• Initialize an integer array freq of size 26 filled with 0s to track the frequency of each lowercase letter ('a' to 'z').
3. Inner Loop (End Index): Loop j from i to n - 1:
	• Increment the frequency count of the current character: freq[s[j] - 'a']++.
	• Initialize mini = 10⁹ (a very large number) and maxi = 0
	• Find Min & Max Frequencies: Loop k from 0 to 25:
		• If freq[k] > 0 (meaning that character is present in the current substring):
			• Update mini = min(mini, freq[k]).
			• Update maxi = max(maxi, freq[k]).
	• Add the beauty of the current substring (maxi - mini) to ans.
4. Return Result: After both loops complete, return ans
==================================================
*/
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int beautySum(string s) {
        int n = s.size();
        int ans = 0;
        for(int i=0;i<n;i++){
            int freq[26] = {0};
            for(int j=i;j<n;j++){
                freq[s[j]-'a']++;
                int mini = 1e9;
                int maxi = 0;
                for(int k=0;k<26;k++){
                    if(freq[k]>0){
                        mini = min(mini,freq[k]);
                        maxi = max(maxi,freq[k]);
                    }
                }
                ans += maxi-mini;
            }
        }
        return ans;
    }
};

int main(){
    string s = "aabcb";
    Solution obj;
    cout << obj.beautySum(s);
    return 0;
}

/*
==================================================
• Time Complexity: O(26 · n²)
    which simplifies to O(n²) — Two nested loops generate all substrings, and the inner loop always checks at most 26 letters.
• Space Complexity: O(1)
    Uses a constant-size array of 26 integers regardless of the input string length.
==================================================
*/