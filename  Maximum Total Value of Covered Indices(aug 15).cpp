//#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    long long maxTotal(vector<int>& nums, string s) {
        vector<int> m;
        int i = 0;
        long long sum = 0;

        for (auto sa : s) {
            if (sa == '1') {
                m.push_back(i);
            }
            i++;
        }

        for(int i=0 ; i<m.size();)
        {
            int l=m[i];
            int r=l;

            while(i+1<m.size() && m[i+1] == m[i]+1)
            {
                i++;
                r=m[i];
            }

            if(l==0)
            {
                for(int j=l ; j<=r ;j++)
                {
                    sum+=nums[j];
                }
            }
            else
            {
            int ym = nums[l-1];

            for(int j=l-1 ; j<=r ; j++)
            {
                sum+=nums[j];
                ym = min(ym,nums[j]);
            }

            sum-=ym;
            }
            i++;
        }   
        return sum;  
    }
};


int main() {
    Solution s;
    vector<int> nums = {1,2,3,4,5};
    string s1 = "11011";
    long long ans = s.maxTotal(nums,s1);
    cout<<"Count of largest sub string is"<< ans;

    return 0;
}