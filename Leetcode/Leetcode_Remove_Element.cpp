#include<iostream>
#include<vector>
using namespace std;




class Solution 
{
public:

    int removeElement(vector<int>& nums, int val) 
    {
        int n=nums.size();
        int k=0;
        if(nums.empty())
        {
            return 0;
        }else
        {
            for(int i=0;i<nums.size();i++)
            {
                if(nums[i]==val)
                {
                    nums.erase(nums.begin()+i);//删除等于val的元素
                    i--;//由于删除元素后，后续元素会前移一位，因此需要将索引回退一位以避免跳过元素
                }
            }
            return nums.size();//返回新数组长度
        }
    }
};

int main()
{
    Solution sol;
    vector<int> nums = {3,2,2,3};
    int val = 3;
    int newLength = sol.removeElement(nums, val);
    cout << "New length: " << newLength << endl;
    
    return 0;
}