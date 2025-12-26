#include<iostream>
#include<vector>
#include<algorithm>


/*int rob(vector<int>& nums) 
{
	int sumOdd = 0;
	int sumEven = 0;

	for (int i = 0; i < nums.size(); i++)
	{
		if (i % 2 == 0)
		{
			sumEven += nums[i];
			sumEven = max(sumOdd, sumEven);
		}
		else
		{
			sumOdd += nums[i];
			sumOdd = max(sumOdd, sumEven);
		}
	}
	return max(sumOdd, sumEven);
}*/

//作者：Ikaruga
//链接：https://leetcode.cn/problems/house-robber/solutions/6157/da-jia-jie-she-by-ikaruga/
//来源：力扣（LeetCode）


//上面是最标准的动态规划解题方式，基本算法思想在链接里


//下面是我自己根据测试内容一点一点调试试出来的，力扣上面的测试都能通过，但我也搞不清具体有什么思想
//整个过程都是从最简单的代码开始改出来的，就因为这个题我动态规划没咋明白，倒是把调试弄明白了。

class Solution
{
public:
    int rob(std::vector<int>& nums)
    {
       
         int n = nums.size();
         if(n==2)
        {
            return std::max(nums[0],nums[1]);
        }
        if(n<2)
        {
            return nums[0];
        }//针对简单情况的直接处理
        
         nums.insert(nums.end(),4,0);//预留几个0
        
         int current=0;//当前节点的最大收益
         int pre_1=nums[1];//隔一个节点的最大收益
         int pre_2=nums[0];//隔两个节点的最大收益
       int Max=0;

        for(int i=2;i<n;i++)
        {
           if(i==2)//针对第三个节点的情况
           {
            current=nums[0]+nums[2];//到达第三个节点的最大收益
            nums[i]=current;//存储当前节点的最大收益
            Max=std::max(nums[1],current);//存储当前最大收益；
            continue;
           }
            current=std::max(nums[i]+pre_2,pre_1+nums[i]);
            nums[i]=current;
            
            pre_2=pre_1;//前移1个节点
            pre_1=nums[i-1];
            Max=std::max(Max,current);

        }
        return Max;
    }


};


int main()
{
    std::vector<int> nums={2,7,9,3,1};
    Solution s;
    std::cout<<s.rob(nums);
}