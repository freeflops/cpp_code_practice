#include<iostream>
#include<queue>
#include<vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *leftNode, TreeNode *rightNode) : val(x), left(leftNode), right(rightNode) {}
};

class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
       if(root==nullptr)    
       {
        return {};
       }
         vector<int> result;
         vector<int> left=inorderTraversal(root->left);
         result.insert(result.end(),left.begin(),left.end());
         result.push_back(root->val);
            vector<int> right=inorderTraversal(root->right);
            result.insert(result.end(),right.begin(),right.end());
                
            return result;

    }
    TreeNode* createSampleTree(const vector<int>& vals)//层序构建二叉树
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
        TreeNode* inorderTraversalHelper(TreeNode* root, vector<int>& result)
        {

            if(root==nullptr)
            {
                return nullptr;
            }
            inorderTraversalHelper(root->left,result);
            result.push_back(root->val);
            inorderTraversalHelper(root->right,result);
            return root;

        }
};



int main()
{
    Solution treeSol;
    vector<int> vals={1,2,3,4,5,6,7};
    TreeNode* root=treeSol.createSampleTree(vals);


    return 0;
}