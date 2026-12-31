/*
Problem: 42. Trapping Rain Water
Difficulty: Hard
Practice Link: "https://leetcode.com/problems/trapping-rain-water/description/?utm=codolio"
==================================================
You are given an array height where each element represents the height of a
bar.
All bars have width 1. After raining, water can be trapped between these bars.
Your task is to calculate the total units of water that can be trapped.
Water can only be trapped if there are taller bars on both the left and right
sides of a position

Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6
Explanation: The above elevation map (black section) is represented by array [0,1,0,2,1,0,1,3,2,1,2,1]. 
In this case, 6 units of rain water (blue section) are being trapped.
==================================================
*/

//Brute force Approach
/*
Algorithm:
    ● For every index i:
        ○ Find the maximum height of all indices on left by finding prefixMax
        ○ Find the maximum height of all indices on the right by finding suffixMax
        ○ Water at i = min(prefixMax[i], suffixMax[i]) - height[i]
    ● Add water for all indices
Note :- we don't need prefixMax as that can be checked ehile traversing
*/

/*
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        //find out prefixmax and suffix max for all indices
        vector<int> prefixMax(n,0),suffixMax(n,0);
        prefixMax[0] = height[0];
        for(int i=1;i<n;i++){
            prefixMax[i] = max(prefixMax[i-1],height[i]);
        }

        suffixMax[n-1] = height[n-1];
        for(int i=n-2;i>=0;i--){
            suffixMax[i] = max(suffixMax[i+1],height[i]);
        }

        //finding total amount of water trapped
        int ans = 0;
        for(int i=0;i<n;i++){
            ans += min(prefixMax[i],suffixMax[i]) - height[i];
        }
        return ans;
    }
};

int main(){
    vector<int> height = {4,2,0,3,2,5};
    Solution obj;
    cout << obj.trap(height);
    return 0;
}
*/

/*
==================================================================
Time Complexity:O(3*N)
Space Complexity: O(2*N) 
    to store prefix and suffix array
==================================================================
*/


//without using prefixMax
/*
class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        //find out suffix max for all indices
        vector<int> suffixMax(n,0);

        suffixMax[n-1] = height[n-1];
        for(int i=n-2;i>=0;i--){
            suffixMax[i] = max(suffixMax[i+1],height[i]);
        }

        //finding total amount of water trapped
        int ans = 0;
        int maxi = 0;
        for(int i=0;i<n;i++){
            maxi = max(maxi,height[i]);
            ans += min(maxi,suffixMax[i]) - height[i];
        }
        return ans;
    }
};
*/

//Optimal Approach(two pointer approach)
/*
==================================================================
Intuition: we only need one (either left or right) to calculate water at given index
Algorithm:
    ● Initialize two pointers: left = 0, right = n - 1
    ● Maintain maxLeft and maxRight
    ● While left <= right:
        ○ If height[left] <= height[right]:
            ■ If height[left] >= maxLeft, update maxLeft
            ■ Else add maxLeft - height[left] to answer
            ■ Move left
        ○ Else:
            ■ If height[right] >= maxRight, update maxRight
            ■ Else add maxRight - height[right] to answer
            ■ Move right
==================================================================
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        //optimal solution (no extra space is used)
        int ans = 0;
        int left = 0,right = n-1;
        int leftMax = 0,rightMax = 0;
        while(left<=right){
            if(height[left] <= height[right]){
                if(height[left] >= leftMax){
                    leftMax = height[left];
                }else{
                    ans += leftMax-height[left];
                }
                left++;
            }else{
                if(height[right] >= rightMax){
                    rightMax = height[right];
                }else{
                    ans += rightMax - height[right];
                }
                right--;
            }
        }
        return ans;
    }
};

int main(){
    vector<int> height = {4,2,0,3,2,5};
    Solution obj;
    cout << obj.trap(height);
    return 0;
}

/*
==================================================================
Time Complexity:O(N)
Space Complexity: O(1)
==================================================================
*/