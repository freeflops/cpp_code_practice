#include<iostream>
#include<vector>
#include<algorithm>


class Solution {
public:
    int minimumTotal(std::vector<std::vector<int>>& triangle) {
        int n = triangle.size();
        if(n==0)
        {
            return 0;
        }
        if(n==1)
        {
            return triangle[0][0];

        }
        for(int i=n-2;i>=0;i--)
        {
            for(int j=0;j<=i;j++)
            {
                triangle[i][j] += std::min(triangle[i+1][j],triangle[i+1][j+1]);
            }
        }
            return triangle[0][0];
        
    }
};

int main()
{
    std::vector<std::vector<int>> triangle = {{2},{3,4},{6,5,7},{4,1,8,3}};
    Solution s;
    std::cout<<s.minimumTotal(triangle);
    return 0;
}