/*
Problem: Flatten Linked List
Platform: Linked List / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/flattening-a-linked-list/1?utm=codolio"
Practice Link: "https://www.naukri.com/code360/problems/flatten-a-linked-list_1112655?utm=codolio&leftPanelTabValue=PROBLEM"
==================================================
Input : head -> 1 -> 2 -> 3 -> 4 -> 5, k = 2
Output : head -> 4 -> 5 -> 1 -> 2 -> 3
Explanation :List after 1 shift to right: head -> 5 -> 1 -> 2 -> 3 -> 4.
List after 2 shift to right: head -> 4 -> 5 -> 1 -> 2 -> 3.
==================================================
*/

//Brute Force Approach
/*
==================================================
Algorithm:
    1. Collect all values: Create an empty list and traverse every node using both next and bottom pointers, storing all data values.
    2. Sort the values: Sort the collected list in ascending order.
    3. Create a new list: Build a new linked list from the sorted values, linking each node using the bottom pointer.
    4. Return the head: Return the head of the newly created flattened list
==================================================
*/

/*
#include <bits/stdc++.h>
using namespace std;

// Structure of Linked List Node
class Node {
public:
    int data;
    Node* next;
    Node* bottom;

    Node(int x) {
        data = x;
        next = nullptr;
        bottom = nullptr;
    }
};

class Solution {
public:
    Node* convert(vector<int>& lis) {
        int n = lis.size();
        if (n == 0) return NULL;
        
        Node* ans = new Node(lis[0]);
        Node* temp = ans;
        for (int i = 1; i < n; i++) {
            Node* newNode = new Node(lis[i]);
            temp->bottom = newNode;
            temp = temp->bottom;
        }
        return ans;
    }

    Node* flatten(Node* head) {
        // Brute Force Solution: O(N*M log(N*M)) time, O(N*M) space
        vector<int> lis;
        Node* temp = head;
        
        while (temp != NULL) {
            Node* temp2 = temp;
            while (temp2 != NULL) {
                lis.push_back(temp2->data);
                temp2 = temp2->bottom;
            }
            temp = temp->next;
        }

        sort(lis.begin(), lis.end());
        return convert(lis);
    }
};

// Traverse using bottom pointers
void print(Node* head) {
    while (head != nullptr) {
        cout << head->data << " ";
        head = head->bottom;
    }
    cout << endl;
}

int main() {
    Node* head = new Node(5);
    head->bottom = new Node(7);
    head->bottom->bottom = new Node(8);
    head->bottom->bottom->bottom = new Node(30);

    head->next = new Node(10);
    head->next->bottom = new Node(20);

    head->next->next = new Node(19);
    head->next->next->bottom = new Node(22);
    head->next->next->bottom->bottom = new Node(50);

    head->next->next->next = new Node(28);
    head->next->next->next->bottom = new Node(35);
    head->next->next->next->bottom->bottom = new Node(40);
    head->next->next->next->bottom->bottom->bottom = new Node(45);
    Solution obj;
    Node* flatHead = obj.flatten(head);
    
    print(flatHead); // Output: 5 7 8 10 19 20 22 28 30 35 40 45 50

    return 0;
}
*/

/*
==================================================
Complexity:
• Time Complexity: O(N*M log(N*M)) time, 
    where N is total length in next side and m is total lenght in bottom side
• Space Complexity: O(N*M) 
==================================================
*/

//Approach 2 : using merge approach of two lists
//This is optimal solution but in worst case it will go to O(n^2*m)
//that's why it will give tle on gfg for last test case
//but this will give correct on coding ninjas and other plateforms
/*
==================================================
Algorithm:
    1. Base Case: If the list is empty (NULL) or has only one vertical column (head->next == NULL), return head.
    2. Recursive Call: Recursively call flatten(head->next) to flatten the rest of the list on the right.
    3. Merge Columns: Merge the current vertical list (head) with the already flattened list (mergeHead) using a dummy node and comparing data values.
    4. Clean Pointers: Attach smaller nodes using the bottom pointer and set next pointers to nullptr.
    5. Return Head: Return the merged list starting after the dummy node (dummyNode->bottom)
==================================================
*/

#include <bits/stdc++.h>
using namespace std;

//  Structure of Linked List Node
class Node {
public:
    int data;
    Node* next;
    Node* bottom;

    Node(int x) {
        data = x;
        next = nullptr;
        bottom = nullptr;
    }
};

class Solution {
  public:
    Node* merge(Node* lis1,Node* lis2){
        Node* dummyNode = new Node(-1);
        Node* res = dummyNode;
        while(lis1!=NULL && lis2!=NULL){
            if(lis1->data < lis2->data){
                res->bottom = lis1;
                res = lis1;
                lis1 = lis1->bottom;
            }else{
                res->bottom = lis2;
                res = lis2;
                lis2 = lis2->bottom;
            }
            res->next = nullptr;
        }
        if(lis1!=NULL) res->bottom = lis1;
        else res->bottom = lis2;
        //mergeHead->next = nullptr
        if(dummyNode->bottom) dummyNode->bottom->next = nullptr;
        return dummyNode->bottom; //return mergeHead after -1
    }
  
    Node* flatten(Node* head) {
        //base case
        if(head == NULL || head->next == NULL) return head;
        //Optimal Solution inplace changes
        Node* mergeHead = flatten(head->next);
        head = merge(mergeHead,head);
        return head;
    }
};

// Traverse using bottom pointers
void print(Node* head) {
    while (head != nullptr) {
        cout << head->data << " ";
        head = head->bottom;
    }
    cout << endl;
}

int main() {
    Node* head = new Node(5);
    head->bottom = new Node(7);
    head->bottom->bottom = new Node(8);
    head->bottom->bottom->bottom = new Node(30);

    head->next = new Node(10);
    head->next->bottom = new Node(20);

    head->next->next = new Node(19);
    head->next->next->bottom = new Node(22);
    head->next->next->bottom->bottom = new Node(50);

    head->next->next->next = new Node(28);
    head->next->next->next->bottom = new Node(35);
    head->next->next->next->bottom->bottom = new Node(40);
    head->next->next->next->bottom->bottom->bottom = new Node(45);
    Solution obj;
    Node* flatHead = obj.flatten(head);
    
    print(flatHead); // Output: 5 7 8 10 19 20 22 28 30 35 40 45 50

    return 0;
}

/*
==================================================
Complexity:
• Time Complexity: O(N*M)
    where N is total length in next side and m is total lenght in bottom side
• Space Complexity: O(N) 
==================================================
*/