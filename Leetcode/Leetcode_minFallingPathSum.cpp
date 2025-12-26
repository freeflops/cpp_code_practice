#include<iostream>
#include<vector>
#include<algorithm>


class Solution {
public:
    int minFallingPathSum(std::vector<std::vector<int>>& matrix) {
        int n = matrix.size();//方格的行列数
        
        for(int i=n-2;i>=0;i--)//从倒数第二行开始，倒数第一行的最小值就是它本省，没必要再算一遍
        {
            for(int j=0;j<n;j++)
            {
                if(j==0)//左边界的值只能从下面或者右下角来获得
                {
                    matrix[i][j] += std::min(matrix[i+1][j],matrix[i+1][j+1]);
                    //minSum = std::min(minSum,matrix[i][j]);
                }
                else if(j==n-1)//右边界的值只能从下面或者左下角来获得
                {
                    matrix[i][j] += std::min(matrix[i+1][j],matrix[i+1][j-1]);
                    //minSum = std::min(minSum,matrix[i][j]);
                }
                else//中间的数，只能从下面，左下角，右下角来获得
                {
                    matrix[i][j] += std::min(matrix[i+1][j],std::min(matrix[i+1][j-1],matrix[i+1][j+1])) ;
                    //minSum = std::min(minSum,matrix[i][j]);
                }
            }
        }
        int minSum = matrix[0][0];//结束执行后，从第一行中找最小和，从第一个元素开始
        for(int i=1;i<n;i++)
        {
            minSum = std::min(minSum,matrix[0][i]);
        }
        return minSum;
        
        
    }
};


int main()
{
    std::vector<std::vector<int>> matrix = {{2,1,3},{6,5,4},{7,8,9}};
    Solution s;
    std::cout<<s.minFallingPathSum(matrix)<<std::endl;
    return 0;
}