#include<iostream>
#include<vector>
#include<algorithm>
#include<stack>
#include<queue>


using namespace std;



struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
    TreeNode(int x,TreeNode* left,TreeNode* right):val(x),left(left),right(right){}
};



class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (root == nullptr) {
            return false;
        }
        int lessSum = targetSum - root->val;
        if (lessSum == 0 && root->left == nullptr && root->right == nullptr) {
            return true;
        }
        return hasPathSum(root->left, lessSum) || hasPathSum(root->right, lessSum);
    }

    TreeNode* creatsampletree(const vector<int>& vec)
    {
        TreeNode* root = new TreeNode(vec[0]);
        queue<TreeNode*> q;
        q.push(root);
        int i = 1;
        while (!q.empty() && i < vec.size()) {
            TreeNode* node = q.front();
            q.pop();
            if (vec[i] != -1) {
                node->left = new TreeNode(vec[i]);
            }
            q.push(node->left);
            i++;
            if (i < vec.size() && vec[i] != -1) {
                node->right = new TreeNode(vec[i]);
            }
            q.push(node->right);
            i++;
        }
        return root;
    }
};


int main()
{
    Solution s;
    vector<int> vec = { 5,4,8,11,-1,13,4,7,2,-1,-1,5,1 };
    TreeNode* root = s.creatsampletree(vec);
    cout << s.hasPathSum(root, 22) << endl;
    return 0;
}