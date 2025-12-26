
#include <vector>
#include <iostream>

using namespace std;


class Solution
{
public:
    int removeDuplicates(vector<int>& nums) 
    {   
        int n=nums.size();
        vector<int>newnums;
        newnums.push_back(nums.front());//将第一个元素加入新数组
        if(nums.size()==0)
        {
             return 0;
        }else
        {

            for(int i=0;i<nums.size();i++)
            {
                if(nums[i]!=newnums.back())
                {
                    newnums.push_back(nums[i]);//检测到不重复元素，加入新数组,新数组内将不存在重复元素且有序
                }
                   
                
            }
            nums=newnums;//将原数组修改为新数组
            return newnums.size();

            

        }
       
    }
};


int main()
{
    Solution sol;
    vector<int> nums = {1,1,2,2,3};
    int newLength = sol.removeDuplicates(nums);
    cout << "New length: " << newLength << endl;
    


    
    return 0;
}