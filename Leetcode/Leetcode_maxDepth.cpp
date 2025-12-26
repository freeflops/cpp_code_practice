#include <iostream>
#include <queue>
#include<algorithm>
#include <vector>
using namespace std;


struct TreeNode
{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(): val(0),left(nullptr),right(nullptr){}
    TreeNode(int x):val(x),left(nullptr),right(nullptr){}
    TreeNode(int x,TreeNode* leftNode,TreeNode* rightNode):val(x),left(leftNode),right(rightNode){}
};



class Solution {
public:
    int maxDepth(TreeNode* root) {
        if(root==nullptr)
        {
            return 0;
        }
        int Left=computeDepth(root->left);
        int Right=computeDepth(root->right);
        return max(Left,Right)+1;


    }
    TreeNode* createSampleTree(const vector<int>& vals)
    {
       if(vals.empty()||vals[0]==-1)
       {
        return nullptr;
       }
       queue<TreeNode*>q;

       TreeNode* root=new TreeNode(vals[0]);//先构建根节点
       q.push(root);
       int i=1;
       while(i<vals.size())
       {
        TreeNode* current=q.front();//初始时刻current指向根节点，后续每次循环指向当前需要添加子节点的父节点
        q.pop();//每次current选中节点后将其弹出队列，下次循环时队列首节点即为下一个需要添加子节点的父节点
        if(i<vals.size()&&vals[i]!=-1)
        {
            current->left=new TreeNode(vals[i]);
            q.push(current->left);
        }
        i++;
        if(i<vals.size()&&vals[i]!=-1)
        {
            current->right=new TreeNode(vals[i]);
            q.push(current->right);
        }
        i++;
       }
         return root;
    }

    

private:
    int computeDepth(TreeNode* Node)
    {
        if(Node==nullptr)
        {
            return 0;

        }
        return max(computeDepth(Node->left),computeDepth(Node->right))+1;
    }
   

};

int main()
{
    vector<int> vec={3,9,20,-1,-1,15,7};
    Solution s;
    TreeNode* root=s.createSampleTree(vec);
    cout<<s.maxDepth(root);
}