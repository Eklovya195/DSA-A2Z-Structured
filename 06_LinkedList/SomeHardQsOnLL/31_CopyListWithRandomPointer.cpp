/*
Problem: 138. Copy List with Random Pointer
Platform: Linked List / Striver A2Z
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/copy-list-with-random-pointer/description/?utm=codolio"
==================================================
Input: head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
Output: [[7,null],[13,0],[11,4],[10,2],[1,0]]
==================================================
*/

//Brute Force Approach (hashmap method)
/*
==================================================
Algorithm:
    1. Traverse the original list and create a copy node for every original node.
    2. Store mapping between original node → copied node using a hashmap.
    3. Traverse the list again:
        ○ Set next pointer of copied node using the map.
        ○ Set random pointer of copied node using the map.
    4. Return the copied head corresponding to original head.
==================================================
*/


/*
#include <bits/stdc++.h>
using namespace std;

// Structure of Linked List Node
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

//Main Solution is here
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if(!head) return NULL;
        //create a copy of all nodes of linked list using unordered map
        //map stores {original,copied}
        unordered_map<Node*,Node*> mp;
        Node* temp = head;
        while(temp!=NULL){
            Node* newNode = new Node(temp->val);
            mp[temp] = newNode;
            temp = temp->next;
        }

        //joined all nodes of copy nodes using original linked list
        temp = head;
        while(temp!=NULL){
            Node* copyNode = mp[temp];
            copyNode->next = mp[temp->next];
            copyNode->random = mp[temp->random];
            temp = temp->next;
        }
        return mp[head];
    }
};

//printing the answer
void print(Node* head) {
    // Map each node pointer to its 0-based index
    unordered_map<Node*, int> indexMap;
    Node* temp = head;
    int idx = 0;
    while (temp != nullptr) {
        indexMap[temp] = idx++;
        temp = temp->next;
    }

    // Print in LeetCode's  format
    cout << "[";
    temp = head;
    while (temp != nullptr) {
        cout << "[" << temp->val << ",";
        if (temp->random != nullptr) {
            cout << indexMap[temp->random];
        } else {
            cout << "null";
        }
        cout << "]";
        if (temp->next != nullptr) cout << ",";
        temp = temp->next;
    }
    cout << "]" << endl;
}


int main() {
    Node* head = new Node(1);
    Node* n1 = new Node(2);
    
    head->next = n1;
    head->random = n1;

    n1->next = nullptr;
    n1->random = n1;
    Solution obj;
    Node* flatHead = obj.copyRandomList(head);
    
    print(flatHead); 
    return 0;
}

*/

/*
==================================================
Complexity:
Time Complexity: O(N)
Space Complexity: O(N) 
    using hashmap of size n
==================================================
*/

//Approach 2 : Optimal Approach
/*
==================================================
Algorithm:
    1. Traverse the list and insert copied nodes in between original nodes.
    2. Traverse again to set random pointers of copied nodes.
    3. Traverse once more to separate original and copied lists.
    4. Return head of the copied list.
==================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Structure of Linked List Node
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

//Main Solution is here
class Solution {
public:
    //Step1: function to insert a copy of 
    //each node in between of original nodes
    void InsertCopyInBetween(Node* head){
        Node* temp = head;
        while(temp!=NULL){
            Node* newNode = new Node(temp->val);
            newNode->next = temp->next;
            temp->next = newNode;
            temp = temp->next->next;
        }
    }

    //Step2: function to connect random  
    //pointer of copied nodes
    void connectRandomPointers(Node* head){
        Node* temp = head;
        while(temp != NULL){
            Node* newNode = temp->next;
            //copy newNode random to temprandom copy node
            if(temp->random) newNode->random = temp->random->next;
            else newNode->random = NULL;
            temp = temp->next->next;
        }
    }

    //Step3: function to retrive deep copy
    //of the linked list
    Node* getCopy(Node* head){
        Node* dummyNode = new Node(-1);
        Node* res = dummyNode;
        Node* temp = head;
        while(temp!=NULL){
            res->next = temp->next;
            temp->next = temp->next->next;

            res = res->next;
            temp = temp->next;
        }
        return dummyNode->next;
    }

    Node* copyRandomList(Node* head) {
        if(!head) return NULL;
        InsertCopyInBetween(head);
        connectRandomPointers(head);
        return getCopy(head);
    }
};

//printing the answer
void print(Node* head) {
    // Map each node pointer to its 0-based index
    unordered_map<Node*, int> indexMap;
    Node* temp = head;
    int idx = 0;
    while (temp != nullptr) {
        indexMap[temp] = idx++;
        temp = temp->next;
    }

    // Print in LeetCode's  format
    cout << "[";
    temp = head;
    while (temp != nullptr) {
        cout << "[" << temp->val << ",";
        if (temp->random != nullptr) {
            cout << indexMap[temp->random];
        } else {
            cout << "null";
        }
        cout << "]";
        if (temp->next != nullptr) cout << ",";
        temp = temp->next;
    }
    cout << "]" << endl;
}


int main() {
    Node* head = new Node(1);
    Node* n1 = new Node(2);
    
    head->next = n1;
    head->random = n1;

    n1->next = nullptr;
    n1->random = n1;
    Solution obj;
    Node* flatHead = obj.copyRandomList(head);
    
    print(flatHead); 
    return 0;
}


/*
==================================================
Complexity:
Time Complexity: O(N)
Space Complexity: O(1)
    space of O(n) is used but that is for retriving answer not for solving problem
==================================================
*/