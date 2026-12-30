/*
Problem: 151. Reverse Words in a String
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/reverse-words-in-a-string/description/?utm=codolio"
==================================================
Problem Recap
Given an input string containing upper-case and lower-case letters, digits, and spaces (' '),
reverse the order of words in the string.
● A word is defined as a sequence of non-space characters.
● Words are separated by at least one space.
● The output should:
○ have no leading or trailing spaces
○ have exactly one space between words

Input: s = "  hello world  "
Output: "world hello"
Explanation: Your reversed string should not contain leading or trailing spaces.
==================================================
*/

/*
==================================================
Approach:
    • Right-to-Left Scan: A pointer i starts at the end of the string (s.size() - 1) and moves backward.
    • Skip Trailing/Extra Spaces: The first inner while loop skips any spaces until it lands on the last character of a word (marked as end).
    • Find Word Boundaries: The second inner while loop moves i backward across non-space characters until it hits the space right before the word (or -1 if it reaches the start of the string).
    • Extract & Append: It slices the word using s.substr(i + 1, end - i). If result already has words, it appends a single " " before adding the new word.
==================================================
*/


#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reverseWords(string s) {
        string result = "";
        int i = s.size() - 1;

        while (i >= 0) {

            // Skip spaces
            while (i >= 0 && s[i] == ' ') {
                i--;
            }

            // If all characters are processed
            if (i < 0) break;

            int end = i;

            // Find the beginning of the word
            while (i >= 0 && s[i] != ' ') {
                i--;
            }

            // Extract the word
            string word = s.substr(i + 1, end - i);

            // Add space between words
            if (!result.empty()) {
                result += " ";
            }
            result += word;
        }
        return result;
    }
};

int main(){
    string s = "a good   example";
    Solution obj;
    cout << obj.reverseWords(s);
    return 0;
}


/*
==================================================
• Time Complexity: O(n)
• Space Complexity: O(1)
    Auxiliary space is O(1) if we don't count string result as it is required to store result
    or you can do inplace also as string are immutable
==================================================
*/

