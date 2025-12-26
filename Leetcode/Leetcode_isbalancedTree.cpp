#include<iostream>
#include<queue> 
#include<vector>


using namespace std;


struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};



class Solution 
{
public:
    bool isBalanced(TreeNode* root) {
        if(root==NULL)
        {
            return true;
        }
    
    int left=maxdepth(root->left);
    int right=maxdepth(root->right);
   if(abs(left-right)>1)
   {
       return false;
   }
   else
   {
       return isBalanced(root->left)&&isBalanced(root->right);//保证每子树都满足平衡二叉树；
   }

    }
private:

    int maxdepth(TreeNode* root)
    {
        if(root==NULL)
        {
            return 0;
        }
        int left=maxdepth(root->left);
        int right=maxdepth(root->right);
        return max(left,right)+1;
    }
    


};

int main()
{
    Solution s;
    TreeNode* root=new TreeNode(1);
    root->left=new TreeNode(2);
    root->right=new TreeNode(3);
    root->left->left=new TreeNode(4);
    root->left->right=new TreeNode(5);
    root->right->left=new TreeNode(6);
    root->right->right=new TreeNode(7);
    cout<<s.isBalanced(root);
    return 0;
}