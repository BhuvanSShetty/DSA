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

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
};

class Solution {
public:

    vector<int> ans;

    void traverse(TreeNode* root)
    {
        if(!root)
            return;

        traverse(root->left);

        ans.push_back(root->val);

        traverse(root->right);
    }

    vector<int> inorderTraversal(TreeNode* root)
    {
        traverse(root);

        return ans;
    }
};

int main() {
    
    Solution s;
    TreeNode* root = new TreeNode();
    root->val = 1;
    root->right = new TreeNode();
    root->right->val = 2;
    root->right->left = new TreeNode();
    root->right->left->val = 3;
    vector<int> ans = s.inorderTraversal(root);
    cout<<"Inorder traversal of binary tree is ";
    for(int i=0;i<ans.size();i++)
        cout<<ans[i]<<" ";
        


    return 0;
}