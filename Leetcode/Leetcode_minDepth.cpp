#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
    TreeNode(int x,TreeNode* left,TreeNode* right):val(x),left(left),right(right){}
};


class Solution
{public:
    int minDepth(TreeNode* root)
    {
        if(root==NULL)
        {
            return 0;
        }
        
        int levelsize=1;//当前层数
        queue<TreeNode*> q;
        q.push(root);   
        while(!q.empty())
        {
            int size=q.size();//当前层的节点数量，每轮处理的节点不包含子节点，所有后加入的子节点将在所在层数中处理
            for(int i=0;i<size;i++)
            {
                TreeNode* current=q.front();
                q.pop();
                if(current->left==NULL&&current->right==NULL)
                {
                    return levelsize;
                }
                if(current->left!=NULL)
                {
                    q.push(current->left);
                }
                if(current->right!=NULL)
                {
                    q.push(current->right);
                }
            }
            levelsize++;
        }
        return levelsize;
       
    }

    TreeNode* creatSampleTree(const vector<int>& vals)
    {
        TreeNode* root = new TreeNode(vals[0]);
       queue<TreeNode*> q;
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


};


int main()
{
    Solution s;
    vector<int> vals={3,9,20,-1,-1,15,7};
    TreeNode* root=s.creatSampleTree(vals);
    cout<<s.minDepth(root)<<endl;
    return 0;
}