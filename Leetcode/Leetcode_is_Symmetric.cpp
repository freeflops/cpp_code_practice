#include<iostream>
#include<queue>
#include<vector>
using namespace std;


struct TreeNode
{
    int  val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(): val(0),left(nullptr),right(nullptr){}
    TreeNode(int x):val(x),left(nullptr),right(nullptr){}
    TreeNode(int x,TreeNode* leftNode,TreeNode* rightNode):val(x),left(leftNode),right(rightNode){}
};

class  Solution 
{
    public:
    bool isSymmetric(TreeNode* root)
    {
        if(root==nullptr)
        {
            return true;
        }
        return isMirror(root->left,root->right);
    }

    TreeNode* buildTree(const vector<int>& vals)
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
    bool isMirror(TreeNode* leftNode,TreeNode* rightNode)
    {
        if(leftNode==nullptr&&rightNode==nullptr)
        {
            return true;
        }
        if(leftNode==nullptr||rightNode==nullptr)
        {
            return false;
        }
        if(leftNode->val!=rightNode->val)
        {
            return false;
        }
        return (leftNode->val==rightNode->val)&&isMirror(leftNode->left,rightNode->right)&&isMirror(leftNode->right,rightNode->left);
            
        
    }
};

int main()
{
    vector<int> vals={1,2,2,3,4,4,3};
    int index=0;
    Solution sol;
    TreeNode* tree=sol.buildTree(vals);
    cout<<(sol.isSymmetric(tree)?"True":"False")<<endl;


    return 0;
}
