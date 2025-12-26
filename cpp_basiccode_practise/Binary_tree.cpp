#include<iostream>
#include<vector>
#include<queue>
using namespace std;



struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *leftNode, TreeNode *rightNode) : val(x), left(leftNode), right(rightNode) {}
};

class TreeSolution
{
public:
    TreeNode* createSampleTree(const vector<int>& vals)//按照层序遍历创建二叉树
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

    TreeNode* create_search_tree(const vector<int>& vals)//创建搜索二叉树
    {
        if(vals.empty()||vals[0]==-1)
        {
            return nullptr;
        }
       
        TreeNode* root=new TreeNode(vals[0]);
        for(int i=1;i<vals.size();i++)
        {
            TreeNode* current=root;
            while(current!=nullptr)
            {
                if(vals[i]<current->val)
                {
                    if(current->left==nullptr)
                    {

                        current->left=new TreeNode(vals[i]);
                        break;
                    }else
                    {
                        current=current->left;
                        continue;
                    }
                    
                }
                if(vals[i]>current->val)
                {
                    if(current->right==nullptr)
                    {
                        current->right=new TreeNode(vals[i]);
                        break;
                    }else
                    {
                        current=current->right;
                        continue;
                    }
                }
                if(vals[i]==current->val)
                {
                    
                    break;

                }
                
            }
        }
        return root;
       
    }

        TreeNode* create_balaced_tree(const vector<int>& vals)//通过数组创建平衡二叉树
        {
            if(vals.empty())
            {
                return nullptr;
            }
            TreeNode* root=new TreeNode(vals[0]);
                    



        }
    void levelOrderTraversal(TreeNode* root)//层序遍历
    {
        if(root==nullptr)
        {
            return;
        }
        queue<TreeNode*>q;
        q.push(root);
        while(!q.empty())
        {
            TreeNode* current=q.front();
            q.pop();
            cout<<current->val<<" ";
            if(current->left!=nullptr)
            {
                q.push(current->left);
                cout<<current->left->val<<" ";

            }
            if(current->right!=nullptr)
            {
                q.push(current->right);
                cout<<current->right->val<<" ";
            }
            cout<<endl;

        }
    }

    void preOrderTraversal(TreeNode* root)//前序遍历
    {
        if(root==nullptr)
        {
            return;
        }
        cout<<root->val<<" ";
        preOrderTraversal(root->left);
        preOrderTraversal(root->right);
    }

    void inOrderTraversal(TreeNode* root)//中序遍历
    {
        if(root==nullptr)
        {
            return;
        }
        inOrderTraversal(root->left);
        cout<<root->val<<" ";
        inOrderTraversal(root->right);
    }

    void postOrderTraversal(TreeNode* root)//后序遍历
    {
        if(root==nullptr)
        {
            return;
        }
        postOrderTraversal(root->left);
        postOrderTraversal(root->right);
        cout<<root->val<<" ";
    }


};




int main()
{   
    TreeSolution treeSol;
    vector<int> vals={1,2,3,4,5,6,7};
    TreeNode* root=treeSol.createSampleTree(vals);
    cout<<"前序遍历结果：";
    treeSol.preOrderTraversal(root);
    cout<<endl; 
    cout<<"中序遍历结果：";
    treeSol.inOrderTraversal(root);
    cout<<endl;
    cout<<"后序遍历结果：";
    treeSol.postOrderTraversal(root);
    cout<<endl;


    return 0;
}