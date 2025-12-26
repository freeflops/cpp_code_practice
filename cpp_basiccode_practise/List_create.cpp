。#include<iostream>
#include<vector>
using namespace std;


struct Node {
    int data;
    Node* next;
    Node(int val):data(val), next(nullptr) {}
    Node():data(0),next(nullptr) {}
    Node(int val,Node* nextNode):data(val), next(nextNode) {}
};

class LinkedList 
{
    public:
        Node* creatList(const vector<int>& nums)
        {
            if(nums.empty()) return nullptr;
            Node* head = new Node(nums[0]);
            Node* current = head;
            for(int i=1;i<nums.size();i++) {
                current->next = new Node(nums[i]);
                current = current->next;
            }
            return head;
        }

        void printList(Node* head)
        {

            Node* current=head;
            while(current!=nullptr)
            {
                cout<<current->data<<endl;
                current=current->next;
            }

        }
    };




int main()
{
    vector<int> nums1={1,2,4};
    LinkedList listcreater;
    Node* List1=listcreater.creatList(nums1);
    listcreater.printList(List1);

    return 0;
}