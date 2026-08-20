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
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(),g.end(),[](int a, int b ){
            return a<b;
        });
        sort(s.begin(),s.end(),[](int a, int b ){
            return a<b;
        });

        int i=0;
        int j=0;
        int cnt=0;

        while(i<g.size() and j<s.size())
        {
            if(s[j] >= g[i])
            {
                i++;
                cnt++;
            }
            j++;
        }
        return cnt;
    }
};

int main() {
    Solution sm;
    vector<int> s ={1,1};
    vector<int> g ={1,2,3};
    cout<< sm.findContentChildren(g,s);
    
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    

    return 0;
}