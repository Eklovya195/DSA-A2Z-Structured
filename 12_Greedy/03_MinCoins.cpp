/*
Problem: Minimum Coins using Greedy Approach (Work only on Indian Rupees)
Platform: Greedy Algorithms / Striver A2Z
Difficulty: Medium
Practice Link: "https://www.geeksforgeeks.org/problems/-minimum-number-of-coins4426/1"
==================================================
You are given a value V (in rupees). You have an infinite supply of Indian currency
denominations:
{1, 2, 5, 10, 20, 50, 100, 500, 1000}.
Your task is to find the minimum number of coins/notes required to make the value V


Input: coins = [1, 2, 5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1. We need 3 coins to make up the amount 11
==================================================
*/

//Approach: Greedy Approach
/*Algorithm:
    This problem works perfectly with a greedy strategy because Indian currency denominations are designed to be greedy-friendly.
    Steps:
    1. Store all coin denominations in an array in increasing order.
    2. Start from the largest denomination.
    3. if the current coin value is less than or equal to n:
        ○ increase cnt by n/coins[i].
        ○ decrease n into n%coins[i].
    4. Move to the next smaller denomination.
    5. Continue until i becomes 0.
    This ensures we always use the largest possible coin first, minimizing the total count
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findMin(int n) {
        vector<int> coins = {1,2,5,10};
        int cnt = 0;
        for(int i=3;i>=0;i--){
            if(coins[i]<=n){
                cnt += n/coins[i];
               n = n%coins[i];
            }
        }
        if(n==0) return cnt;
        return -1;
    }
};

int main(){
    int n = 121;
    Solution obj;
    cout << obj.findMin(n);
    return 0;
}

/*
Complexity Analysis:
==================================================
Time Complexity: O(4)
Space Complexity: O(4)
==================================================
*/