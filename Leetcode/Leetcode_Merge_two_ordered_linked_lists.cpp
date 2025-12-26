#include <iostream>
#include <string>
using namespace std;


 struct ListNode {
      int val;
      ListNode *next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode *next) : val(x), next(next) {}
  };
 
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy,*tail;
        tail=&dummy;
        while(list1 != nullptr && list2 != nullptr) {
           if(list1->val<=list2->val) {
               tail->next=list1;
               list1=list1->next;
           } else {
               tail->next=list2;
               list2=list2->next;
           }
              tail=tail->next;
        }
        if(list1 != nullptr) {
            tail->next=list1;
        } else {
            tail->next=list2;
        }
        return dummy.next;
    }
};

static void printList(ListNode* head) {
    ListNode* current = head;
    while (current != nullptr) {
        cout << current->val << " ";
        current = current->next;
    }
    cout << endl;
}

int main()
{
    Solution sol;
    ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(4)));//1 2 4
    ListNode* list2 = new ListNode(1, new ListNode(3, new ListNode(4)));//1 3 4
    ListNode* mergedList = sol.mergeTwoLists(list1, list2);
    printList(mergedList); // Expected output: 1 1 2 3 4 4
  
    return 0;
}