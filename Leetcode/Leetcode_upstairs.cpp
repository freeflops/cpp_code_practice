#include<iostream>
#include<vector>
#include<chrono>
using namespace std;


//


class Solution {
public: 
    int climbStairs(int n)
    {

        if(n<=2) 
        {
            return n;
        }
        vector<int> dp(n+1,0);
        dp[1]=1;
        dp[2]=2;
        for(int i=3;i<=n;i++)
        {

            dp[i]=dp[i-1]+dp[i-2];

        }
        return dp[n];

    }
    

    int function(int n)
    {
        if(n<=2)
        {
            return n;
        }
        return function(n-1)+function(n-2);
    }
};


int main()
{
    Solution sol;
    int n=45;
    cout<<sol.climbStairs(n)<<endl;

    auto start = chrono::high_resolution_clock::now();
    sol.climbStairs(n);
    auto end = chrono::high_resolution_clock::now();
    auto duration=chrono::duration_cast<chrono::microseconds>(end-start);
    cout<<"动态规划执行时间："<<duration.count()<<"微秒"<<endl;
    start = chrono::high_resolution_clock::now();
    sol.function(n);    
    end = chrono::high_resolution_clock::now();     
    duration=chrono::duration_cast<chrono::microseconds>(end-start);
    cout<<"递归执行时间："<<duration.count()<<"微秒"<<endl; 


    return 0;
}