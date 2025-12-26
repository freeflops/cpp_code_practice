#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>

using namespace std;


struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        if(nums.size()==0) return nullptr;
        TreeNode* root = new TreeNode(nums[nums.size()/2]);
        vector<int> left(nums.begin(),nums.begin()+nums.size()/2);//创建左右子树
        vector<int> right(nums.begin()+nums.size()/2+1,nums.end());//创建左右子树
        root->left = sortedArrayToBST(left);//递归创建左右子树
        root->right = sortedArrayToBST(right);
        return root;
    }
};


int main(){
 
    vector<int> nums = {-10,-3,0,5,9};
    Solution sol;
    TreeNode* root = sol.sortedArrayToBST(nums);
    cout<<root->val<<endl;
    
    return 0;
}