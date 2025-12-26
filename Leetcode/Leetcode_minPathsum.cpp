#include<iostream>
#include<vector>
#include<algorithm>



class Solution
{
    public:
    int minPathSum(std::vector<std::vector<int>>& grid)
    {
        int m=grid.size();//列
        int n=grid[0].size();//行
       
        for(int j=1;j<m;j++)//第一行
        {
            grid[j][0]+=grid[j-1][0];
        }
        for(int i=1;i<n;i++)//第一列
        {
            grid[0][i]+=grid[0][i-1];
        }

        for(int i=1;i<m;i++)
        {
            for(int j=1;j<n;j++)
            {
                grid[i][j]=std::min(grid[i][j]+grid[i-1][j],grid[i][j]+grid[i][j-1]);
            }//其余元素只能从左边或者上面来

        }
       return grid[m-1][n-1];
       
    }
};
int main()
{
    std::vector<std::vector<int>> grid={{1,3,1},{1,5,1},{4,2,1}};
    Solution s;
    std::cout<<s.minPathSum(grid)<<std::endl;
    return 0;
}