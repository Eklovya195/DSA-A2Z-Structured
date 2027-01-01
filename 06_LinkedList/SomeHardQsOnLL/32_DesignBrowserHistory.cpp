/*
Problem: 1472. Design Browser History
Platform: Linked List / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/design-browser-history/description/"
==================================================
Input: head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
Output: [[7,null],[13,0],[11,4],[10,2],[1,0]]
==================================================
*/

//Approach: Doubly Linked list implementation
/*
==================================================
Algorithm:
    1. Initialization (BrowserHistory(homepage)):
        • Allocate a new Node containing homepage with both prev and next set to nullptr.
        • Point curr to this initial node.
    2. Visiting a Page (visit(url)):
        • Create a new Node with url.
        • Attach it after the current node (curr->next = newNode)—this automatically drops any forward history after curr.
        • Link the new node back to the current node (newNode->prev = curr).
        • Advance curr to newNode.
    3. Moving Backward (back(steps)):
        • While steps > 0 and curr->prev is not nullptr, move curr = curr->prev and decrement steps.
        • Return curr->url.
    4. Moving Forward (forward(steps)):
        • While steps > 0 and curr->next is not nullptr, move curr = curr->next and decrement steps.
        • Return curr->url.
==================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    string url;
    Node* prev;
    Node* next;

    Node(const string& _url) {
        url = _url;
        prev = nullptr;
        next = nullptr;
    }
};

class BrowserHistory {
private:
    Node* curr = nullptr;

public:
    BrowserHistory(string homepage) {
        curr = new Node(homepage);
    }

    void visit(string url) {
        Node* newNode = new Node(url);
        curr->next = newNode;
        newNode->prev = curr;
        curr = newNode;
    }

    string back(int steps) {
        while (steps > 0 && curr->prev) {
            curr = curr->prev;
            steps--;
        }
        return curr->url;
    }

    string forward(int steps) {
        while (curr->next && steps > 0) {
            curr = curr->next;
            steps--;
        }
        return curr->url;
    }
};

int main() {
    // Replicates LeetCode 1472 Example 1
    BrowserHistory* browserHistory = new BrowserHistory("leetcode.com");
    
    browserHistory->visit("google.com");       // You are in "leetcode.com". Visit "google.com"
    browserHistory->visit("facebook.com");     // You are in "google.com". Visit "facebook.com"
    browserHistory->visit("youtube.com");      // You are in "facebook.com". Visit "youtube.com"
    
    cout << browserHistory->back(1) << endl;    // Output: facebook.com
    cout << browserHistory->back(1) << endl;    // Output: google.com
    cout << browserHistory->forward(1) << endl; // Output: facebook.com
    
    browserHistory->visit("linkedin.com");     // Visits "linkedin.com", clears forward history ("youtube.com")
    
    cout << browserHistory->forward(2) << endl; // Output: linkedin.com (cannot move forward)
    cout << browserHistory->back(2) << endl;    // Output: google.com
    cout << browserHistory->back(7) << endl;    // Output: leetcode.com (stops at homepage)

    return 0;
}


/*
==================================================
Complexity:
• Time Complexity: O(1) 
    for BrowserHistory() and visit(); O(min(steps,N)) for back() and forward(), 
    where N is the number of visited pages.
• Space Complexity: O(N) 
    to store each visited URL node in memory.
==================================================
*/
