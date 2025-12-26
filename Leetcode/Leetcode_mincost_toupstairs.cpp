#include<iostream>
#include<vector>
#include<algorithm>

//爬楼成本问题
//动态规划思想，
class Solution
{
    public:
    int minCostClimbingStairs(std::vector<int>& cost) 
    {
        int n=cost.size();

        int current_cost=0;//当前的cost的最小成本，这个值取决它前面两个节点到达它的最小值
        int pre_1=0;//到达当前节点前一个节点的最小陈本cost[i-1]
        int pre_2=0;//到达当前节点前两个节点的最小成本cost[i-2]
        for(int i=2;i<=n;i++)//这里要最大循环到n，n是楼顶，结束条件就是到达楼顶cost[n],这道题就是在求到达cost[n]的最小成本
            {
            current_cost=std::min(pre_1+cost[i-1],pre_2+cost[i-2]);
            pre_2=pre_1;//因为下一个循环要求的是下一个节点，所以两个节点的值要前移
            pre_1=current_cost;//pre_1前移
        }
        return current_cost;//直接返回楼顶成本就行了，上面的循环已经解决楼顶成本问题
    }
};



int main()
{
    std::vector<int> cost={10,15,20};
    Solution s;
    std::cout<<s.minCostClimbingStairs(cost)<<std::endl;
    return 0;
}  