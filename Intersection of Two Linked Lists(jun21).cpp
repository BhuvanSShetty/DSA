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

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};  

class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode *a = headA;
        ListNode *b = headB;
        
        while (a != b) {
            a = a ? a->next : headB;
            b = b ? b->next : headA;
        }
        
        return a;
    }
};

int main() {
    Solution s;
    ListNode* headA = new ListNode(4);
    headA->next = new ListNode(1);
    ListNode* headB = new ListNode(5);
    headB->next = new ListNode(0);
    headB->next->next = new ListNode(1);
    ListNode* intersection = new ListNode(8);
    headA->next->next = intersection;
    headB->next->next->next = intersection;
    intersection->next = new ListNode(4);
    intersection->next->next = new ListNode(5);
    ListNode* result = s.getIntersectionNode(headA, headB);
    if (result) {
        cout << "Intersection Node Value: " << result->val << endl;
    } else {
        cout << "No Intersection" << endl;
    }
    return 0;
}