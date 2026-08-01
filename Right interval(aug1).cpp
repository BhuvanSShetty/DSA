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
    vector<int> findRightInterval(vector<vector<int>>& intervals) {

        int n = intervals.size();

        vector<pair<int,int>> starts;

        for (int i = 0; i < n; i++) {
            starts.push_back({intervals[i][0], i});
        }

        sort(starts.begin(), starts.end());

        vector<int> ans(n, -1);

        for (int i = 0; i < n; i++) {

            int end = intervals[i][1];

            int low = 0;
            int high = n - 1;
            int ansIndex = -1;

            while (low <= high) {

                int mid = low + (high - low) / 2;

                if (starts[mid].first >= end) {
                    ansIndex = starts[mid].second;
                    high = mid - 1;
                }
                else {
                    low = mid + 1;
                }
            }

            ans[i] = ansIndex;
        }

        return ans;
    }
};


int main() {
    Solution sol;
    vector<vector<int>> intervals = {{1, 2}, {2, 3}, {3, 4}};
    vector<int> result = sol.findRightInterval(intervals);
    printf("Right intervals: ");
    for (int index : result) {
        printf("%d ", index);
    }
    printf("\n"); 
    return 0;
}