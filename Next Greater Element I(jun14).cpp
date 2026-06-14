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
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        stack<int> s;
        unordered_map<int,int> mp;
        for(int i=nums2.size()-1; i>=0 ; --i)
        {
            while(!s.empty() && s.top()<=nums2[i] )
                s.pop();
            
            mp[nums2[i]]=(s.empty())?-1:s.top();
            s.push(nums2[i]);
        }

        vector<int> res;
        for (int num : nums1) {
            res.push_back(mp[num]);
        }

        return res;
    }
};

int main() {
    Solution s;
    vector<int> nums1 = {4,1,2};
    vector<int> nums2 = {1,3,4,2};
    vector<int> ans = s.nextGreaterElement(nums1, nums2);
    cout<<"Next greater element is ";
    for(int i=0;i<ans.size();i++)
        cout<<ans[i]<<" ";
    return 0;
}