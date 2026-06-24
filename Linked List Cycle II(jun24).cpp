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
    ListNode *detectCycle(ListNode *head) {
        if (head == nullptr || head->next == nullptr) {
            return nullptr;
        }
        
        ListNode* ptr1 = head;   
        ListNode* ptr2 = head;   
        ListNode* temp = head;  
        while (ptr2 != nullptr && ptr2->next != nullptr) {
            ptr1 = ptr1->next;            
            ptr2 = ptr2->next->next;     
            
            if (ptr1 == ptr2) {           
                while(temp!=ptr1)
                {
                    temp=temp->next;
                    ptr1=ptr1->next;
                    
                }
                return temp;
            }
        }
        
        return nullptr;
        
    }
};

int main() {
    Solution s;
    ListNode* head = new ListNode(3);
    head->next = new ListNode(2);
    head->next->next = new ListNode(0);
    ListNode* cycleNode = new ListNode(-4);
    head->next->next->next = cycleNode;
    cycleNode->next = head->next; // Create a cycle     
    ListNode* result = s.detectCycle(head);
    if (result) {
        cout << "Cycle starts at node with value: " << result->val << endl;   
    } else {
        cout << "No cycle detected." << endl;
    }  
    

    return 0;
}