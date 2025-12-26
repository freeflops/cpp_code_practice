#include<iostream>
#include<vector>
#include<algorithm>>


class Solution {
public:
    int uniquePathsWithObstacles(std::vector<std::vector<int>>& obstacleGrid) {
      

        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));

        for (int i = 0; i < m; i++) {
            if (obstacleGrid[i][0] == 1) break;
            dp[i][0] = 1;// 初始化第一列，如果有障碍物那么下列全部不能走，能走到地方标1
            //标1表示这个地方只有一个路径
        }
        for (int j = 0; j < n; j++) {
            if (obstacleGrid[0][j] == 1) break;
            dp[0][j] = 1;//跟上面一样
        }
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (obstacleGrid[i][j] == 1) continue;
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];//一个节点的可行路径等于左边和上面的路径之和
            }
        }
        return dp[m - 1][n - 1];

    }
};