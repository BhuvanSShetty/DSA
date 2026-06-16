#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <queue>


using namespace std;
class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> newa(nums);
        for(auto num :nums)
            newa.push_back(num);

        return newa;
    }
};

int main() {
    Solution s;
    vector<int> nums = {1,2,1};
    vector<int> res = s.getConcatenation(nums);
    for(auto num : res)
        cout << num << " ";

    return 0;
}