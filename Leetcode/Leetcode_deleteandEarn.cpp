#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>


class Solution
{
public:
    int deleteAndEarn(std::vector<int>& nums)
    {
        std::unordered_map<int, int> trans,dp;// trans[i] = i * nums[i],dp表后面用来动态规划用
        int max_num = 0;
        for(const int&num:nums)// 统计数组中每个数字出现的次数
        {
            trans[num] += num;//统计一个数字的总值，trans的下标就是原数
            max_num = std::max(max_num,num);// 记录最大数作为dp执行的右边界
        }
        //没有出现的数字对应value默认是0
        dp[0] = 0;
        dp[1] = trans.count(1)?trans[1]:0;// 初始化
        for(int i=2;i<=max_num;i++)//执行到max_num,所有数据才处理完
        {
            dp[i]=std::max(dp[i-2]+trans[i],dp[i-1]);//如果选了当前数字，i-1就不能要，i-2可以要；如果不选就继承上一个状态

        }
        return dp[max_num];// 返回最大值，这时候每个值都被顺次处理过了
      
    }
      
    


};

int main()
{
    std::vector<int> nums = {3,4,2};
    Solution s;
    std::cout<<s.deleteAndEarn(nums)<<std::endl;
    return 0;
}
