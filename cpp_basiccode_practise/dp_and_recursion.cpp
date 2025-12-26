#include<iostream>
#include<vector>
#include<chrono>
using namespace std;


//


class Solution {
public: 
    int climbStairs(int n)//动态规划思想，特点是重叠子问题，新问题是在已经解决的问题上发展过来的
    {                     //空间复杂度O(n)，时间复杂度O(n)，当前计算结果就是下一次结果的基础，不存在递归调用栈的开销
                          //递归的问题就是在调用自身的时候会产生大量的重复计算，不同分支内一定会产生重复计算
                          //动态规划解决了这个问题，子问题不会重复计算，每一步都是有效的，保存在堆栈中方便后续调用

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
    

    int function(int n)//经典做法，时间复杂度O(2^n)，空间复杂度O(n)
    {                  //优点是只管简洁，针对性强，一眼看就能明白
                       //缺点是存在大量重复计算，效率低下，n大于40时基本无法接受，执行时间是dp的几百万倍（没夸张）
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
    cout<<sol.function(n)<<endl;

    auto start = chrono::high_resolution_clock::now();
    sol.climbStairs(n);
    auto end = chrono::high_resolution_clock::now();
    auto duration=chrono::duration_cast<chrono::microseconds>(end-start);
    cout<<"动态规划执行时间："<<duration.count()<<"微秒"<<endl;

//-----------------------------------------

    start = chrono::high_resolution_clock::now();
    sol.function(n);    
    end = chrono::high_resolution_clock::now();     
    duration=chrono::duration_cast<chrono::microseconds>(end-start);
    cout<<"递归执行时间："<<duration.count()<<"微秒"<<endl; 


    return 0;
}