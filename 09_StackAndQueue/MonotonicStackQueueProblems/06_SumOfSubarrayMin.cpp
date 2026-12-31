/*
Problem: 907. Sum of Subarray Minimums
Difficulty: Medium
Practice Link: "https://leetcode.com/problems/sum-of-subarray-minimums/description/?utm=codolio"
==================================================
You are given an integer array arr of size n.
For every possible contiguous subarray, find the minimum element of that
subarray and add all those minimum values together.
Since the answer can be very large, return it modulo 10⁹ + 7.
In simple words:
👉 Generate all subarrays → find the minimum in each → sum them all.

Input: arr = [3,1,2,4]
Output: 17
Explanation: 
Subarrays are [3], [1], [2], [4], [3,1], [1,2], [2,4], [3,1,2], [1,2,4], [3,1,2,4]. 
Minimums are 3, 1, 2, 4, 1, 1, 2, 1, 1, 1. Sum is 17.
==================================================
*/

//Brute force Approach
/*
Algorithm:
    Initialize sum = 0
    ● Fix the starting index i
    ● Initialize mini = arr[i]
    ● Extend the subarray to the right using index j
    ● Update mini for every extension
    ● Add mini to sum
    ● Repeat for all starting indices
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        int mod = 1e9 + 7;
        int sum = 0;
        for(int i = 0; i < n; i++) {
            int mini = arr[i];
            for(int j = i; j < n; j++) {
                mini = min(mini, arr[j]);
                sum = (sum + mini) % mod;
            }
        }
        return sum;
    }
};

int main(){
    vector<int> arr= {3,1,2,4};
    Solution obj;
    cout << obj.sumSubarrayMins(arr);
    return 0;
}



/*
==================================================================
Time Complexity: O(N²)
    Two nested loops generate all subarrays
Space Complexity: O(1)
    Only variables are used.
==================================================================
*/


//Optimal Approach(Monotonic Stack)
/*
==================================================================
Algorithm:
    1. Find Left Boundaries (getNSL):
	    • Traverse from left to right using a monotonic stack to find the nearest strictly smaller element's index (nsl[i]) for each element (default -1).
    2. Find Right Boundaries (getNSR):
        • Traverse from right to left using a monotonic stack to find the nearest smaller or equal element's index (nsr[i]) for each element (default n).
    3. Calculate Total Contribution:
        • For each index i, count valid subarrays where arr[i] is the minimum: ways = (i - nsl[i]) * (nsr[i] - i).
        • Add (arr[i] * ways) % (10^9 + 7) to ans and return ans
==================================================================
*/

/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    //function to find nsl
    vector<int> getNSL(vector<int>& arr,int n){
        vector<int> result(n,-1);
        //Monotonic stack is storing index
        stack<int> st;
        st.push(0);
        for(int i=1;i<n;i++){
            while(!st.empty() && arr[st.top()] >= arr[i]){
                st.pop();
            }

            if(!st.empty()){
                result[i] = st.top();
            }
            st.push(i);
        }
        return result;
    }

    //function to find nsr
    vector<int> getNSR(vector<int>& arr,int n){
        vector<int> result(n,n);
        //Monotonic stack is storing index
        stack<int> st;
        st.push(n-1);
        for(int i=n-2;i>=0;i--){
            while(!st.empty() && arr[st.top()] > arr[i]){
                st.pop();
            }

            if(!st.empty()){
                result[i] = st.top();
            }

            st.push(i);
        }
        return result;
    }
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        const int M = 1e9+7;
        long long ans = 0;
        vector<int> nsl = getNSL(arr,n);
        vector<int> nsr = getNSR(arr,n);
        
        //get ans
        for(int i=0;i<n;i++){
            long long ls = i-nsl[i]; //left meh kitne elements honge
            long long rs = nsr[i]-i; //right meh kitne element honge
            long long totalways = ls*rs; //totalways of subarray
            long long totalSum = (arr[i]*totalways)%M; //calculating total sum
            ans = (ans+totalSum)%M;
        }
        return (ans)%M;
    }
};

int main(){
    vector<int> arr= {3,1,2,4};
    Solution obj;
    cout << obj.sumSubarrayMins(arr);
    return 0;
}
*/

/*
==================================================================
Time Complexity: O(N)
    Each element is pushed and popped once from stack.
Space Complexity: O(N)
    Stack and helper arrays are used.
==================================================================
*/