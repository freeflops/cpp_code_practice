#include<iostream>
#include<vector>
#include<algorithm>


// 当我们判断以某个点为正方形右下角时最大的正方形时，那它的上方，左方和左上方三个点也一定是某个正方形的右下角，否则该点为右下角的正方形最大就是它自己了。这是定性的判断，那具体的最大正方形边长呢？我们知道，该点为右下角的正方形的最大边长，最多比它的上方，左方和左上方为右下角的正方形的边长多1，最好的情况是是它的上方，左方和左上方为右下角的正方形的大小都一样的，这样加上该点就可以构成一个更大的正方形。 但如果它的上方，左方和左上方为右下角的正方形的大小不一样，合起来就会缺了某个角落，这时候只能取那三个正方形中最小的正方形的边长加1了。假设dpi表示以i,j为右下角的正方形的最大边长，则有
// dp[i][j] = min(dp[i-1][j-1], dp[i-1][j], dp[i][j-1]) + 1
// 当然，如果这个点在原矩阵中本身就是0的话，那dp[i]肯定就是0了。

//上面就是代码思想，实际上要这么做的话，肯定要从matrix[1][1]开始检测了，
class Solution 
{

public:
    int maximalSquare(std::vector<std::vector<char>>& matrix)
    {
        int m=matrix.size(), n=matrix[0].size();//行列大小
       std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));//创建dp数组作为matrix数组的整型映射，用0填充节省一个判断语句
        int maxSide=0;
        for(int i=0;i<m;i++)
        {
            for(int j=0;j<n;j++)
            {
                if(matrix[i][j]=='1')//矩阵中为1,查看是否符合条件是否能扩展
                {
                    if(i==0||j==0)//第一行或第一列
                    {
                       dp[i][j]=1;//matrix里是多少dp里就是多少，边界条件就是初始条件
                    }else{
                        dp[i][j]=std::min(std::min(dp[i-1][j-1], dp[i-1][j]), dp[i][j-1])+1;//挑最小边扩展
                    }
                }
                maxSide = std::max(maxSide, dp[i][j]);//更新最大边长
                
            }
        }
         int maxSquare = maxSide * maxSide;
        return maxSquare;
    }
        

}; 

   


int main()
{
    std::vector<std::vector<char>> matrix = {{'1','0','1','0','0'},{'1','0','1','1','1'},{'1','1','1','1','1'},{'1','0','0','1','0'}};
    Solution s;
    std::cout<<s.maximalSquare(matrix)<<std::endl;
    return 0;
}