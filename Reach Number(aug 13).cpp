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
    int reachNumber(int target) {
        if(target==1)
            return 1;

        if(target<0)
            target= -target;


        long long low = 1;
        long long high = 1000000000LL;
        long long n = 0;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            long long sum = mid * (mid + 1) / 2;

            if (sum >= target) {
                n = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        long long cur = n * (n + 1) / 2;

        while ((cur - target) % 2 != 0) {
            n++;
            cur += n;
        }

        return n;
    }
};

int main() {
    Solution s;
    int target = 3;
    int ans = s.reachNumber(target);
    cout<<"Count of largest sub string is"<< ans;

    return 0;
}