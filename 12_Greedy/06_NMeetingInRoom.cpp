/*
Problem: Activity Selection (Maximum non overlapping intervals)
Platform: Greedy Algorithms / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/activity-selection-1587115620/1?utm=codolio"
==================================================
You are given two arrays start[] and finish[] of size N.
For each meeting i:
● start[i] is the starting time
● finish[i] is the ending time
Only one meeting can take place in the room at any time.
Your task is to find the maximum number of meetings that can be conducted and print the
order (1-based index) in which these meetings will be performed.

Input: start[] = [1, 3, 0, 5, 8, 5], finish[] = [2, 4, 6, 7, 9, 9]
Output: 4
Explanation: One possible selection is activities {0, 1, 3, 4} with time intervals (1, 2), (3, 4), (5, 7), and (8, 9).
 Each activity starts after the previous one finishes, so a total of 4 activities can be performed.
==================================================
*/

//Greedy Approach (Sort by finishing time)
/*
Approach: This is same as famous problem as finding maximum non overlapping intervals using Greedy 
Algorithm:
    To schedule the maximum number of meetings, we always prefer the meeting that ends
    earliest, because it frees the room as soon as possible for the next meetings.
    Steps:
    1. Store each meeting as a pair of (start time,end time).
    2. Sort all meetings by their end time.
    3. Select the first meeting and set its end time as the last occupied time.
    4. Traverse the remaining meetings:
        ○ If a meeting’s start time is strictly greater than the last selected meeting’s end time, select it.
        ○ increase the cnt of such meetings
        ○ Update the last occupied end time.
    5. Continue until all meetings are checked.
    6. Return the cnt.
    This greedy choice guarantees the maximum number of non-overlapping meetings
*/


#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    static bool comp(const pair<int,int> &a,const pair<int,int> &b){
        return a.second < b.second;
    }
  
    int activitySelection(vector<int> &start, vector<int> &finish) {
        //maximum non overlapping problem
        int n = start.size();
        //store start and finish time as  pair
        vector<pair<int,int>> activity(n);
        for(int i=0;i<n;i++){
            activity[i] = {start[i],finish[i]}; 
        }
        //sort according to the finish time
        sort(activity.begin(),activity.end(),comp);
        int cnt = 1;
        //keep first finishing time as first end
        int end = activity[0].second;
        for(int i=1;i<n;i++){
            if(activity[i].first>end){
                cnt++;
                end = activity[i].second;
            }
        }
        return cnt;
        
    }
};

int main(){
    vector<int> start = {1, 3, 0, 5, 8, 5};
    vector<int> finish = {2, 4, 6, 7, 9, 9};
    Solution obj;
    cout << obj.activitySelection(start,finish);
    return 0;
}

/*
==================================================
Complexity Analysis:
Time Complexity: O(N log N)
    Sorting meetings by end time dominates the complexity.
Space Complexity: O(N)
    Extra space is used to store meeting pair
==================================================
*/