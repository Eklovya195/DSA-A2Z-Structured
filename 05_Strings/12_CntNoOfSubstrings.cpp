/*
Problem: Substrings with K Distinct
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/count-number-of-substrings4528/1"
==================================================
You are given a string s consisting of lowercase characters and an integer k, 
You have to count all possible substrings that have exactly k distinct characters.

Input: s = "abc", k = 2
Output: 2
Explanation: Possible substrings are ["ab", "bc"]
==================================================
*/

/*
==================================================
Algorithm:
    1. Helper Function (slidingWindow(s, k)): Counts substrings with at most k distinct characters.
        • Initialize: Left pointer i = 0, right pointer j = 0, frequency map mp, and cnt = 0.
        • Expand: Add s[j] to mp.
        • Shrink (mp.size() > k): Decrement s[i] in mp, erase it if count hits 0, and increment i until distinct characters ≤ k.
        • Count: Add (j - i + 1) to cnt (every substring ending at j and starting between i and j is valid).
        • Repeat: Move j to n - 1 and return cnt.
    2. Main Function (countSubstr(s, k)):
        • Return slidingWindow(s, k) - slidingWindow(s, k - 1)
==================================================
*/

//Approach 1 : 2 pass solution using unordered_map
//Gives TLE in GFG because of unordered_map high overhead
/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int slidingWindow(string& s,int k){
        unordered_map<char,int> mp;
        int n = s.size();
        int i = 0;
        int j = 0;
        int cnt = 0;
        while(j<n){
            mp[s[j]]++;
            while(mp.size()>k){
                mp[s[i]]--; //shrink the window
                if(mp[s[i]]==0){
                    mp.erase(s[i]);
                }
                i++;
            }
            cnt += (j-i+1); //cnt all subarray ending at j <=k elements
            j++;
        }
        return cnt;
    }
  
    int countSubstr(string& s, int k) {
        return slidingWindow(s,k)-slidingWindow(s,k-1);
    }
};

int main(){
    string s = "abc";
    int k = 2;
    Solution obj;
    cout << obj.countSubstr(s,k);
    return 0;
}
*/

/*
==================================================
• Time Complexity: O(N) 
    Runs two linear sliding-window passes (2 * O(2N)).
• Space Complexity: O(1)
     At most 26 lowercase English letters in mp.
==================================================
*/

/*
==================================================
Algorithm:
    1. Initialize: Set i_max = 0 (furthest valid left), i = 0 (nearest valid left), j = 0 (right), frequency map mp, and cnt = 0.
    2. Expand: Add s[j] to mp (mp[s[j]]++).
    3. Fix Invalid Window (mp.size() > k): Shrink from i, remove zero-frequency characters from mp, and reset i_max = i.
    4. Minimize Window (mp[s[i]] > 1): Drop duplicate characters from the left (i++) until s[i] appears only once, isolating the smallest valid window [i...j].
    5. Count: If mp.size() == k, add (i - i_max + 1) to cnt (every substring ending at j and starting between i_max and i has exactly k distinct characters).
    6. Repeat: Increment j until n and return cnt
==================================================
*/

//Approach 2 : 1 pass solution using unordered_map
//Gives TLE in GFG because of unordered_map high overhead
/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //one pass solution
    int countSubstr(string& s, int k) {
        unordered_map<char,int> mp;
        int n = s.size();
        int i = 0;
        int j = 0;
        int i_max = 0;
        int cnt = 0;
        while(j<n){
            mp[s[j]]++;
            while(mp.size()>k){
                mp[s[i]]--; //shrink the window
                if(mp[s[i]]==0){
                    mp.erase(s[i]);
                }
                i++;
                i_max = i;
            }
            
            //get the smallest substring with k size
            while(mp[s[i]]>1){
                mp[s[i]]--;
                i++;
            }
            
            if(mp.size()==k) cnt += (i-i_max+1);
            j++;
        }
        return cnt;
    }
};

int main(){
    string s = "abc";
    int k = 2;
    Solution obj;
    cout << obj.countSubstr(s,k);
    return 0;
}
*/

/*
==================================================
• Time Complexity: O(N)
    Single pass; j, i, and i_max each move forward at most N times.
• Space Complexity: O(K) (or O(1) for fixed lowercase English letters)
    Stores at most k + 1 distinct characters in mp.
==================================================
*/

/*
==================================================
Algorithm:
    1. Initialize: Create a frequency array freq[26] = {0}, distinct = 0, three pointers i_max = 0 (furthest valid left), i = 0 (nearest valid left), j = 0 (right), and cnt = 0.
    2. Expand (j): If freq[s[j] - 'a'] == 0, increment distinct. Increment freq[s[j] - 'a'].
    3. Fix Invalid Window (distinct > k): Decrement freq[s[i] - 'a']; if it hits 0, decrement distinct. Increment i and reset i_max = i.
    4. Minimize Window (freq[s[i] - 'a'] > 1): Drop duplicate characters from the left (i++) until s[i] has a frequency of 1, isolating the smallest valid window [i...j].
    5. Count: If distinct == k, add (i - i_max + 1) to cnt (every substring ending at j and starting between i_max and i has exactly k distinct characters).
    6. Repeat: Increment j until n and return cnt
==================================================
*/

//optimal solution
//Approach 3 : 1 pass solution using freq array
#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //one pass solution
    int countSubstr(string& s, int k) {
        int freq[26] = {0};
        int n = s.size();
        int i = 0,j = 0,i_max = 0;
        int distinct = 0;
        int cnt = 0;
        while(j<n){
            if(freq[s[j]-'a']==0) distinct++;
            freq[s[j]-'a']++;
            while(distinct>k){
                freq[s[i]-'a']--; //shrink the window
                if(freq[s[i]-'a']==0){
                    distinct--;
                }
                i++;
                i_max = i;
            }
            
            //get the smallest substring with k size
            while(freq[s[i]-'a']>1){
                freq[s[i]-'a']--;
                i++;
            }
            
            if(distinct==k) cnt += (i-i_max+1);
            j++;
        }
        return cnt;
    }
};

int main(){
    string s = "abc";
    int k = 2;
    Solution obj;
    cout << obj.countSubstr(s,k);
    return 0;
}

/*
==================================================
• Time Complexity: O(N) 
    Single pass with strict O(1) array lookups; j, i, and i_max each move forward at most N times.
• Space Complexity: O(1)
    Fixed array of size 26.
==================================================
*/