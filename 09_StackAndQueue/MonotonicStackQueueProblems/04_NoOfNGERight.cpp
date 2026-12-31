/*
Problem: Count Greater on Right Queries
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/number-of-nges-to-the-right/1?utm=codolio"
==================================================
You are given an array of N integers and Q queries.
Each query gives an index, and for that index you have to find how many
elements to the right are strictly greater than the element at that index.
In simple words, for a given index i, count all j such that:
        j > i
        arr[j] > arr[i]

Input: arr[] = [3, 4, 2, 7, 5, 8, 10, 6], queries = 2, indices[] = [0, 5]
Output: [6, 1]
Explanation: Greater elements to the right of 3(index 0) are 4,7,5,8,10,6. 
Greater elements to the right of 8(index 5) is only 1.
==================================================
*/

//Naive Approach
/*
Algorithm:
    1. Initialize: Create an empty list ans to store query results.
    2. Process Queries: For each index idx in indices:
        • Set cnt = 0.
        • Scan j from idx + 1 to n - 1; if arr[j] > arr[idx], increment cnt.
        • Append cnt to ans.
    3. Return: Return ans
*/


/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<int> countGreater(vector<int> &arr, vector<int> &indices) {
        int n = arr.size();
        int q = indices.size();
        int i = 0;
        vector<int> ans;
        while(i != q){
            int idx = indices[i];
            int val = arr[indices[i]];
            int cnt = 0;
            for(int j=idx+1;j<n;j++){
                if(arr[j]>val) cnt++;
            }
            i++;
            ans.push_back(cnt);
        }
        return ans;
    }
};

int main(){
    vector<int> arr = {3, 4, 2, 7, 5, 8, 10, 6};
    vector<int> indicies = {0,5};
    Solution obj;
    vector<int> ans = obj.countGreater(arr,indicies);
    for(const auto it:ans){
        cout << it << " ";
    }
    return 0;
}
*/


/*
==================================================================
Time Complexity: O(Q*N)
Space Complexity: O(1)
==================================================================
*/


//Optimal Approach(two pointer approach)
/*
==================================================================
Algorithm:
   
==================================================================
*/

#include<bits/stdc++.h>
using namespace std;



int main(){
    vector<int> arr = {3, 4, 2, 7, 5, 8, 10, 6};
    vector<int> indicies = {0,5};
    Solution obj;
    vector<int> ans = obj.countGreater(arr,indicies);
    for(const auto it:ans){
        cout << it << " ";
    }
    return 0;
}

/*
==================================================================
Time Complexity:O(N)
Space Complexity: O(1)
==================================================================
*/