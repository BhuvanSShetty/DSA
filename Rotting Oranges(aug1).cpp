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
    vector<int> dir = {-1, 0, 1, 0, -1};

    bool isValid(int x, int y, int m, int n) {
        return x >= 0 && x < m && y >= 0 && y < n;
    }

    int orangesRotting(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        queue<pair<int,int>> q;
        int fresh = 0;

        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 2)
                    q.push({i, j});

                else if (grid[i][j] == 1)
                    fresh++;
            }
        }

        
        if (fresh == 0)
            return 0;

        int minutes = 0;

        while (!q.empty()) {

            int size = q.size();

            while (size--) {

                auto it = q.front();
                q.pop();

                int x = it.first;
                int y = it.second;

                for (int k = 0; k < 4; k++) {

                    int newx = x + dir[k];
                    int newy = y + dir[k + 1];

                    if (isValid(newx, newy, m, n) &&
                        grid[newx][newy] == 1) {

                        grid[newx][newy] = 2;
                        fresh--;

                        q.push({newx, newy});
                    }
                }
            }

            
            if (!q.empty())
                minutes++;
        }

        if (fresh > 0)
            return -1;

        return minutes;
    }
};

int main() {

    Solution sol;
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}

    };
    int result = sol.orangesRotting(grid);
    cout << "Minutes until all oranges rot: " << result << endl;
    
    

    return 0;
}