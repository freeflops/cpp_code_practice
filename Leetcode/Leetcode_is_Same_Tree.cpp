#include<iostream>
#include<queue>
using namespace std;

struct TreeNode 
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *leftNode, TreeNode *rightNode) : val(x), left(leftNode), right(rightNode) {}
};

class   Solution
{
public:
    bool isSameTree(TreeNode* p,TreeNode* q)
    {
        if(p==nullptr&&q==nullptr)
        {
            return true;
        }   
        if(p==nullptr||q==nullptr)
        {
            return false;
        }
        if(p->val!=q->val)
        {
            return false;
        }
        return isSameTree(p->left,q->left)&&isSameTree(p->right,q->right);


    }

    TreeNode* buildTree(const vector<int>& vals,int& index)
    {
        if(index>=vals.size()||vals[index]==-1)
        {
            index++;
            return nullptr;
        }
        TreeNode* node=new TreeNode(vals[index]);
        index++;
        node->left=buildTree(vals,index);
        node->right=buildTree(vals,index);
        return node;
    }
};



int main()
{
    vector<int> vals1={1,2,-1,-1,3,-1,-1};
    vector<int> vals2={1,2,-1,-1,3,-1,-1};
    int index1=0;
    int index2=0;
    Solution sol;   
    TreeNode* tree1=sol.buildTree(vals1,index1);
    TreeNode* tree2=sol.buildTree(vals2,index2);
    bool result=sol.isSameTree(tree1,tree2);
    cout<<"两棵树是否相同："<<(result?"是":"否")<<endl;



    return 0;   
}



