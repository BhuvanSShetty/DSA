#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <climits>
#include <cmath>
#include <numeric>
#include <deque>

using namespace std;

class Solution {
public:
    int solve(vector<int>& coins, int amount) {
        if (amount == 0) return 0;
        if (amount < 0) return 1e9;

        int ans = 1e9;

        for (int coin : coins) {
            ans = min(ans, 1 + solve(coins, amount - coin));
        }

        return ans;
    }

    int coinChange(vector<int>& coins, int amount) {
        int ans = solve(coins, amount);
        return ans >= 1e9 ? -1 : ans;
    }

};
class Solution1 {
public:
    int solve(vector<int>& coins, int amount, vector<int>& dp) {
        if (amount == 0) return 0;
        if (amount < 0) return 1e9;

        if (dp[amount] != -1) return dp[amount];

        int ans = 1e9;

        for (int coin : coins) {
            ans = min(ans, 1 + solve(coins, amount - coin, dp));
        }

        return dp[amount] = ans;
    }

    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, -1);

        int ans = solve(coins, amount, dp);

        return ans >= 1e9 ? -1 : ans;
    }
};
int main() {

    Solution1 s;
    vector<int> coins = {186,419,83,408};
    int amount = 6249;
    int res = s.coinChange(coins, amount);
    cout << res << endl;
    

    return 0;
}
//