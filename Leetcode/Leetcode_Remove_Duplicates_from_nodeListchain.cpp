 #include <iostream>
 #include <vector>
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
    ListNode* deleteDuplicates(ListNode* head)
    {
        ListNode* current=head;
        ListNode* tails=head;
        int mask=current->val;  
        current=current->next;
        if(current==nullptr)
        {
            return head;
        }
        while(current!=nullptr )
        {
            if(current->val==mask)
            {
                current=current->next;
                tails->next=current;
            }
            else
            {
                mask=current->val;
                tails=current;
                current=current->next;
            }
        }
        return head;
        
    }

    void printList(ListNode* head)
    {

        ListNode* current=head;
        while(current!=nullptr)
        {
            cout<<current->val<<endl;
            current=current->next;
        }

    }
};



int main()
{   ListNode* list=new ListNode(1,new ListNode(1,new ListNode(2,new ListNode(3,new ListNode(3)))));
    Solution sol;
    ListNode* result=sol.deleteDuplicates(list);
    sol.printList(result);
    
    return 0;
}